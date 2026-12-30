"""Verify Phantasia's generated-source style and the complete linked DLL.

    python3 verify.py

The generator's token digests bind the reviewed editorial pass to the compiled
sources. The reference digest and cmp cover the entire image, including NE
headers, relocation ordering and data that function-only comparisons omit.
No registration data or byte excerpts are printed on failure.
"""
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'gen'))
import humanize
from csplit import split, tokens
import prepare


def check_sources(directory):
    directory = Path(directory)
    report = json.loads((directory / 'HUMANIZE.JSON').read_text())
    expected_functions = {name: addr for addr, (name, _) in humanize.FUNCTIONS.items()}
    found = set(); members = 0
    for unit, digest in report['token_sha256'].items():
        text = (directory / unit).read_text('latin1')
        assert not humanize.PLACEHOLDERS.search(text), f'{unit}: placeholder name'
        actual = hashlib.sha256(json.dumps(humanize.significant(text)).encode()).hexdigest()
        assert digest == actual, f'{unit}: generated tokens changed after the editorial pass'
        assert not re.search(r'(?:0x[0-9a-fA-F]{2}\s*,\s*){2}0x[0-9a-fA-F]{2}\b|(?:\\x[0-9a-fA-F]{2}){3}', text), f'{unit}: raw hex run'
        for kind, a, b in tokens(text):
            assert kind != 'word' or text[a:b] not in {'asm', '_asm', '__asm', '__emit__'}, f'{unit}: inline byte emission'
        clean = re.sub(r' /\* \+0x[0-9A-F]+ \*/', '', text)
        annotated, count = humanize.annotate_structs(clean, SimpleNamespace(p=SimpleNamespace(header_text='')))
        assert annotated == text, f'{unit}: missing or incorrect member offsets'
        members += count
        pending = ''
        for item in split(text):
            if item[0] == 'func':
                name = item[2]
                assert name in expected_functions, f'{unit}: function lacks a domain name'
                seg, off = expected_functions[name].split(':')
                address = f'{int(seg):02X}:{off.upper()}'
                assert pending.rstrip().endswith(f' * Original address: {address}.\n */'), f'{name}: missing address block'
                if name in humanize.QUIRKS:
                    assert humanize.QUIRKS[name] in pending, f'{name}: missing quirk explanation'
                found.add(name); pending = ''
            else:
                pending += item[1]
        gotos = re.findall(r'\bgoto\s+(\w+)\s*;', text)
        assert gotos == (['ordinary', 'ordinary'] if unit == 'E5.C' else []), f'{unit}: unreviewed goto'
    assert found == set(expected_functions), 'Missing or repeated function ownership'
    assert len(found) == report['functions'], 'Incorrect function count'
    assert members == report['annotated_members'], 'Incorrect member count'
    return len(found), members


def main():
    functions, members = check_sources(HERE)
    built = HERE / 'EWEPNT.DLL'
    digest = hashlib.sha256(built.read_bytes()).hexdigest()
    assert digest == prepare.SHA, 'Whole-DLL SHA-256 differs from the recorded reference'
    result = subprocess.run(['cmp', '-s', str(built), str(prepare.DLL)])
    assert result.returncode == 0, f'cmp -s exit {result.returncode}'
    subprocess.run([sys.executable, str(HERE / 'fdiff.py')], check=True)
    print(f'Source audit: 0 placeholders, {functions} described functions, {members} member offsets')
    print(f'Whole DLL: {built.stat().st_size} bytes; cmp -s exit 0; SHA-256 {digest}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
