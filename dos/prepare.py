"""Generate the whole-DLL build inputs for EWEPNT.DLL in build/whole-dll/.

    python3 build/whole-dll/prepare.py

Writes one C translation unit per original object (its functions in address order, from the
verified shards), the module data segments as typed C initialisers, EWEPNT.DEF, the kernel
import DEFs, BUILD.LNK and RUN.BAT.  src/ and build/partNN are only read.
"""
import os, json, re, sys
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
sys.path.insert(0, str(HERE / 'gen'))
import wholedll, implib, humanize

DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC30 = DEDOS / 'toolchains/bc30'
WGLIB = DEDOS / 'research/etele-wg2/toolchain/WG20DLIB'
DLL = DEDOS / 'research/nextgen-bbs/linux-live/byo-all/phantasia/EWEPNT.DLL'      # read only
SHA = 'aed479d16f8b2058ba7dc1498c72b5bf19f3cd07f094a4e2b3badb74c7c6735f'
FLAGS = '-c -ml -2 -O1 -W- -k- -K -Z- -d'


class Project:
    src = ROOT / 'src'
    dll = DLL
    out = HERE
    shards = [f'part{n:02}' for n in range(1, 6)]
    shard_dirs = {'part05': HERE / 'seg6'}
    stubbed = set()                 # code segments whose functions are not reconstructed yet
    sdk_headers = set()
    optional_includes = set()
    # the module block of data segment 7, which part01 names as its first member only
    source_edits = {'part01': [
        ('extern char ew_s7_0000[], ew_s7_0045[], ew_s7_004f[], ew_s7_0050[];',
         'typedef struct ew_module {\n    char descrp[25];\n    int (far *lonrou)();\n    int (far *sttrou)();\n    void (far *stsrou)();\n'
         '    int (far *injrou)();\n    int (far *lofrou)();\n    void (far *huprou)();\n    void (far *mcurou)();\n'
         '    void (far *dlarou)();\n    void (far *finrou)();\n} EW_MODULE;\nextern EW_MODULE ew_s7_0000;\n'
         'extern char ew_s7_0045[], ew_s7_004f[], ew_s7_0050[];'),
        ('stzcpy(ew_s7_0000, gmdnam(ew_s7_0045), 25);', 'stzcpy(ew_s7_0000.descrp, gmdnam(ew_s7_0045), 25);'),
        ('register_module(ew_s7_0000);', 'register_module(&ew_s7_0000);'),
        # the first 34 bytes of a record, as part03 (EW_CLASS) and part04 (ring_duration) name them
        ('char reserved_00[34];', 'double d0000, d0008, d0010, d0018;\n    int ring_duration;'),
    ], 'part04': [
        # the original writes the ordinary attack once (its constant 0.5 follows the text of the
        # cases before it in the data segment): the two cases that end with it go to it
        ('        ewe_seg5_1202();\n        amount = ORDINARY_ATTACK;\n        break;\n    case 8:',
         '        ewe_seg5_1202();\n        goto ordinary;\n    case 8:'),
        ('        if (DEFENDER->holy_water <= 0) {\n            amount = ORDINARY_ATTACK;\n            break;\n        }',
         '        if (DEFENDER->holy_water <= 0) goto ordinary;'),
        ('    case 0:\n        amount = ORDINARY_ATTACK;\n        break;\n    }\n    ATTACK_AMOUNT(ew_attack_0431);',
         '    case 0:\n    ordinary:\n        amount = ORDINARY_ATTACK;\n        break;\n    }\n    ATTACK_AMOUNT(ew_attack_0431);'),
    ]}
    # types of tables no shard names at their own address
    data_hints = [('part03', (10, 0x80), 'extern int near x[4][4];'), ('part03', (10, 0xA0), 'char *x[4][4];')]
    extra_symbols = {}
    # run-time library functions the shards call (code segment 1) and the functions of code
    # segment 6 they name
    extra_functions = {'fabs': (1, 0x01A8), 'sqrt': (1, 0x0B4D), 'floor': (1, 0x0B96), 'pow': (1, 0x0C31), 'F_FTOL': (1, 0x0E8B),
                       }
    always_rename = []
    pre_include = []
    reset_pragmas = ['#pragma option -a- -Od -O1 -Z- -k- -r -O-p -O-g']
    reset_align = ['#pragma option -a-']
    functions_unaligned = False
    ds_symbol = True                # MK_FP(_DS, n): a named address in the object's own data segment
    ds_objects = True               # ... the data unit's object at that address
    # original objects in link order: code (segment, start, end) and the data segment each loads
    objects = [
        # pool: the object defines its whole data segment itself, as the original's source file
        # did: its variables up to that offset (but for the images of its functions' initialised
        # local arrays, which the compiler emits), then the functions' literals
        dict(name='E2', code=(2, 0, 0x14D3), data=7, pool=0x45),
        dict(name='E3', code=(3, 0, 0x2773), data=8, pool=0x348, images=[(0x240, 0x348)]),
        dict(name='E9', code=None, data=9, dname='D09'),
        # (own_spans: tables the code indexes from one: it names an address before each)
        dict(name='E4', code=(4, 0, 0x3ABA), data=10, pool=0xE0, images=[(0, 8)],
             own_spans=[(0x20, 0x80), (0x80, 0xA0), (0xA0, 0xE0)]),
        dict(name='E5', code=(5, 0, 0x2F77), data=11, pool=2),
        dict(name='E6A', code=(6, 0x0000, 0x114B), data=12, pool=8),
        dict(name='E6B', code=(6, 0x114B, 0x12E7), data=13, pool=0),
        dict(name='E6C', code=(6, 0x12E7, 0x17CE), data=14, pool=0),
        dict(name='E6D', code=(6, 0x17CE, 0x1937), data=15, pool=0x10),
    ]

    def __init__(self):
        assert sha256(DLL.read_bytes()).hexdigest() == SHA
        sh = json.loads((ROOT / 'shards.candidates.json').read_text())
        self.ranges = [(s['name'], r['segment'], r['start'], r['end_exclusive']) for s in sh['shards'] for r in s['ranges']]
        self.ranges.append(('part05', 6, 0, 0x1937))
        self.functions = []; self.symbol = {}
        for sid in self.shards:
            m = json.loads((self.shard_dirs.get(sid, self.src) / f'{sid}_map.json').read_text())
            for f in m['functions']:
                a = m['symbols'][f['symbol']]
                self.functions.append((a['segment'], a['offset'], f['size'], sid))
                self.symbol[(a['segment'], a['offset'])] = f['symbol'].lstrip('_')
        self.functions.sort()
        for o in self.objects:
            if o['code'] is None or o['code'][0] in self.stubbed: continue
            seg, at, end = o['code']
            for s, off, n, sid in self.functions:
                if s == seg and o["code"][1] <= off < end: assert off == at, (s, hex(off), hex(at)); at += n
            assert at == end, (seg, hex(at))
        self.imports = implib.read(WGLIB / 'GALIMP.LIB'); self.imports.update(implib.read(WGLIB / 'GSBLIMP.LIB'))
        self.header_text = '\n'.join(p.read_text(encoding='latin1') for p in sorted((BC30 / 'INCLUDE').glob('*.[hH]')))
        self.header_words = set(re.findall(r'[A-Za-z_]\w*', self.header_text))
        self.sdk_typenames = {'FILE', 'size_t', 'va_list'}
        self.part02_constants()
        # kernel exports the C headers declare (the shards call them through their own types)
        libc = '\n'.join((BC30 / 'INCLUDE' / h).read_text(encoding='latin1') for h in ('STDIO.H', 'DOS.H'))
        self.libc = {n[1:].lower() for n in self.imports.values()} & set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', libc))

    def part02_constants(self):
        """part02 reads the floating constants of data segment 8 through their offsets
        (DATA_DOUBLE(0xa23)) and its text through DATA_STRING(off): each becomes a named,
        typed object of the data unit."""
        text = (self.src / 'part02.c').read_text(encoding='latin1')
        subs = [(r'^#define DATA_(DOUBLE|FLOAT|STRING)\(off\).*$', ''),
                (r'\bDATA_STRING\(\s*(0[xX][0-9a-fA-F]+|\d+)\s*\)', r'((char *)MK_FP(_DS, \1))')]
        syms = {}; decls = []
        for kind, off in sorted(set(re.findall(r'\bDATA_(DOUBLE|FLOAT)\(\s*(0[xX][0-9a-fA-F]+)\s*\)', text))):
            name = f'ew_const_{int(off, 16):04x}'
            syms[name] = ('int', 8, int(off, 16)); decls.append(f'extern {kind.lower()} {name};')
            subs.append((r'\bDATA_%s\(\s*%s\s*\)' % (kind, off), name))
        subs.append((r'\A', '\n'.join(decls) + '\n'))
        self.source_subs = {'part02': subs}
        self.extra_symbols = {'part02': syms}

    def include_dirs(self, sid):
        return [self.src, ROOT / 'build' / sid]

    def owner(self, seg, off):
        for sid, s, a, b in self.ranges:
            if s == seg and a <= off < b: return sid
        return None

    def owned_name(self, addr, name):
        return self.symbol.get((addr[1], addr[2])) == name

    def in_object(self, obj, seg, off):
        c = obj['code']
        return c is not None and c[0] == seg and c[1] <= off < c[2]

    def defines(self, sid, obj):
        d = {'__BORLANDC__': 0x400}
        if obj['code'][0] == 5 and sid == 'part04': d['PART04_SEG5'] = 1
        if sid == 'part05': d['SEG6_OBJECT'] = obj['data']
        return d

    def import_name(self, module, ordinal):
        name = self.imports[(module, ordinal)]
        assert name.startswith('_')
        return name[1:].lower()

    def known_sdk(self, name):
        return name in self.libc


def segopts(o):
    n = o['name']
    return (f'-zC{n}_TEXT -zR{n}_DATA -zTFAR_DATA -zS{n}_GRP -zD{n}_DATA -zG{n}_GRP -zBFAR_DATA\n'
            f'-zE{n}_DATA -zFFAR_DATA -zH{n}_GRP')


def main():
    p = Project()
    for stale in list(HERE.glob('E[0-9]*.C')) + list(HERE.glob('D[0-9][0-9].C')): stale.unlink()
    g = wholedll.Generator(p)
    report = g.run()
    humanize.finish(g)
    for r in report: print(r)
    print(f'{len(g.log)} notes in GENERATE.LOG')
    rep = getattr(g, 'data_report', [])
    if rep:
        at = next(i for i, l in enumerate(rep) if l.startswith('all data units'))
        for l in rep[at:]:
            if not l: break
            print(l)
    crlf = lambda s: s.replace('\n', '\r\n')
    (HERE / 'EWEPNT.DEF').write_bytes(crlf(
        "LIBRARY EWEPNT\nPROTMODE\nDESCRIPTION 'EWEPNT.DLL'\nEXPORTS\n"
        "     BCC286_EXE\n     _INIT__EWEPNTMOD=_%s\n" % g.fn_name[(2, 0)].upper()).encode())
    # import libraries for the two kernel DLLs under the module names the original records
    # (MAJORBBS, GALGSBL): IMPLIB from module definitions listing the SDK libraries' ordinals
    by_mod = {}
    for (mod, ordinal), name in sorted(p.imports.items()): by_mod.setdefault(mod, []).append((ordinal, name))
    implibs = []
    for mod, stem in (('MAJORBBS', 'GALIMP'), ('GALGSBL', 'GSBLIMP')):
        d = [f'LIBRARY {mod}', 'EXPORTS'] + [f'    {name} @{ordinal}' for ordinal, name in by_mod[mod]]
        for (m, ordinal), names in sorted(g.import_alias.items()):
            if m == mod: d += [f'    _{n.upper()} @{ordinal}' for n in sorted(names)]
        (HERE / f'{mod}.DEF').write_bytes(crlf('\n'.join(d) + '\n').encode())
        implibs.append((stem, mod))
    bat = ['@echo off']
    objs = []; libobjs = []
    for o in p.objects:
        (HERE / f'{o["name"]}.CFG').write_bytes(crlf(f'{FLAGS}\n{segopts(o)}\n-Ib:\\include\n').encode())
        if o['code'] is not None:
            bat.append(f'b:\\bin\\bcc @{o["name"]}.CFG {o["name"]}.C > {o["name"]}.LOG')
            (libobjs if o.get('library') else objs).append(o['name'])
        if 'pool' in o: continue
        bat.append(f'b:\\bin\\bcc @{o["name"]}.CFG {o["dname"]}.C > {o["dname"]}.LOG')
        (libobjs if o.get('library') else objs).append(o['dname'])
    bat += [f'b:\\bin\\implib {stem}.LIB {mod}.DEF > {stem}.LOG' for stem, mod in implibs]
    bat += ['b:\\bin\\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto failed', 'echo 0 > LINK.RC', 'goto done',
            ':failed', 'echo 1 > LINK.RC', ':done', 'exit']
    (HERE / 'RUN.BAT').write_bytes(crlf('\n'.join(bat) + '\n').encode())
    lnk = 'p:\\c0phdll p:\\fpdmy +\n' + ' +\n'.join(objs) + '\nEWEPNT.DLL\nEWEPNT.MAP /m\n' \
          'p:\\phapi b:\\lib\\mathh GALIMP GSBLIMP /Twd /s /n\nEWEPNT.DEF\n'
    (HERE / 'BUILD.LNK').write_bytes(crlf(lnk).encode())


if __name__ == '__main__':
    main()
