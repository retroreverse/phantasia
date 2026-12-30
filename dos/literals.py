"""Find the original address of every constant a code unit's compiler emits itself.

    python3 build/whole-dll/literals.py            (after a build made with --plain-literals)

A floating constant or string literal in a function makes the compiler put the value in the
object's own data segment, ahead of the data unit's objects.  In the original those values are
objects of the data segment at addresses of their own.  For every reference the built object
makes to its own data (an OMF fix-up to its data SEGDEF), the original holds the constant's
address at the same place of the same function.  Writes LITERALS.JSON:
    {object: {"function seg:off": [[own offset, original offset, size, hex bytes], ...]}}
prepare.py then names those data-unit objects in the code units instead of the constants.
"""
import json, struct, sys, re
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'gen'))
from wholedll import NE
import omfdump, prepare


def obj_fixups(path, dataseg):
    """Code offsets of 16-bit offset fix-ups whose target is the object's own data segment."""
    out = []
    for line in omfdump.dump(path, True):
        m = re.match(r'\s+FIXUP (\S+)\+(0x[0-9a-f]+) loc (\d+) frame (.*?) target (.*?) disp (0x[0-9a-f]+)$', line)
        if m and m.group(1).endswith('_TEXT') and m.group(5) == 'SEG ' + dataseg:
            if m.group(3) == '1': out.append(int(m.group(2), 16))      # (2: the segment itself)
    return sorted(out)


def main():
    p = prepare.Project()
    A, B = NE(prepare.DLL), NE(HERE / prepare.DLL.name)
    fns = json.loads((HERE / 'FUNCTIONS.JSON').read_text())
    res = {}
    for o in p.objects:
        if o['code'] is None or o['code'][0] in p.stubbed: continue
        seg, lo, hi = o['code']; dseg = o['data']
        own = B.segs[dseg - 1]['size'] - A.segs[dseg - 1]['size']
        sites = obj_fixups(HERE / (o['name'] + '.OBJ'), o['name'] + '_DATA')
        ca, cb = A.segs[seg - 1]['data'], B.segs[seg - 1]['data']; da, db = A.segs[dseg - 1]['data'], B.segs[dseg - 1]['data']
        starts = sorted(v[1] for v in fns.values() if v[0] == seg and lo <= v[1] < hi)
        xs = sorted({struct.unpack_from('<H', cb, s)[0] for s in sites})
        assert all(x < own for x in xs), (o['name'], own, [hex(x) for x in xs if x >= own])
        per = {}
        for s in sites:
            x = struct.unpack_from('<H', cb, s)[0]; y = struct.unpack_from('<H', ca, s)[0]
            size = min([v for v in xs if v > x] + [own]) - x
            fn = max(v for v in starts if v <= s)
            ok = db[x:x + size] == da[y:y + size]
            row = [x, y, size, db[x:x + size].hex(), ok]
            per.setdefault(f'{seg}:{fn:04x}', [])
            if row not in per[f'{seg}:{fn:04x}']: per[f'{seg}:{fn:04x}'].append(row)
        bad = sum(not r[4] for rows in per.values() for r in rows)
        print(f'{o["name"]}: {own} bytes of its own, {len(xs)} constants, {len(sites)} references, {bad} whose bytes differ from the original object')
        res[o['name']] = per
    (HERE / 'LITERALS.JSON').write_text(json.dumps(res, indent=1))


if __name__ == '__main__':
    main()
