"""Build EWEPNT.DLL from the generated sources, headless.

    python3 build/whole-dll/build.py [--no-prepare]

Runs prepare.py, then RUN.BAT under DOSBox Staging (Borland C++ 3.0 BCC, TLINK 5.0),
prints every compiler error and the linker log, and exits 0 only if TLINK returned 0 with no
error line, source audits pass and the entire EWEPNT.DLL matches the reference.
"""
import re, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import dos

if '--no-prepare' not in sys.argv and (HERE.parent / 'shards.candidates.json').exists():
    subprocess.run([sys.executable, str(HERE / 'prepare.py')], check=True)
for stale in list(HERE.glob('*.OBJ')) + list(HERE.glob('*.LOG')) + [HERE / n for n in ('LINK.RC', 'EWEPNT.DLL', 'EWEPNT.MAP', 'GALIMP.LIB', 'GSBLIMP.LIB', 'EWELIB.LIB')]:
    if stale.name != 'GENERATE.LOG': stale.unlink(missing_ok=True)
rc = dos.run(HERE, 'RUN.BAT', 1500)
bad = 0
for log in sorted(HERE.glob('[EDX]*.LOG')):
    text = log.read_text('cp437', 'replace')
    errs = [l for l in text.splitlines() if l.startswith('Error') or l.startswith('Fatal')]
    warns = sum(l.startswith('Warning') for l in text.splitlines())
    obj = log.with_suffix('.OBJ').exists()
    if errs or not obj:
        bad += 1; print(f'{log.stem}: {len(errs)} errors, object {"made" if obj else "MISSING"}')
        for l in errs[:int(next((a.split('=')[1] for a in sys.argv if a.startswith('--errors=')), 12))]: print('   ', l)
    else:
        print(f'{log.stem}: ok ({warns} warnings)')
link = (HERE / 'LINK.LOG').read_text('cp437', 'replace') if (HERE / 'LINK.LOG').exists() else ''
code = (HERE / 'LINK.RC').read_text().strip() if (HERE / 'LINK.RC').exists() else '?'
lines = [l for l in link.splitlines() if l.strip()]
errors = [l for l in lines if l.startswith(('Error', 'Fatal'))]
undefined = [l for l in errors if 'Undefined symbol' in l]
print(f'dosbox exit {rc}; TLINK exit {code}; linker errors {len(errors)}; unresolved symbols {len(undefined)}')
for l in lines[:40]: print('   ', l)
ok = rc == 0 and code == '0' and not errors and not bad and (HERE / 'EWEPNT.DLL').exists()
if ok:
    import hashlib, prepare
    built = HERE / 'EWEPNT.DLL'
    digest = hashlib.sha256(built.read_bytes()).hexdigest()
    if digest != prepare.SHA:
        print(f'FAIL: SHA-256 mismatch: got {digest}, expected {prepare.SHA}', file=sys.stderr)
        ok = False
    elif prepare.DLL.exists():
        cmp_rc = subprocess.run(['cmp', '-s', str(built), str(prepare.DLL)]).returncode
        if cmp_rc != 0:
            print(f'FAIL: cmp -s exit {cmp_rc}', file=sys.stderr)
            ok = False
        else:
            print(f'Whole DLL: {built.stat().st_size} bytes; cmp -s exit 0; SHA-256 {digest}')
    else:
        print(f'Whole DLL: {built.stat().st_size} bytes; SHA-256 {digest} (matches recorded reference)')
sys.exit(0 if ok else 1)
