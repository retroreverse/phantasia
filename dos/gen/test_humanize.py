"""Editorial regression checks. Run: python3 -m unittest discover -s gen -p 'test_*.py'."""
import contextlib
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

HERE = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(HERE / 'gen'), str(HERE)]
import humanize
import verify
import fdiff


class NamesAndLayout(unittest.TestCase):
    def test_lexical_rename_preserves_literals_comments_and_macro_arguments(self):
        source = '#define VALUE "d09_05d2" /* d09_05d2 */\nchar *s = "\\\"d09_05d2";\n#define BUFFER d09_05d2\nd09_05d2[0] = \'x\';\n'
        result = humanize.rename(source)
        self.assertEqual(result, source.replace('#define BUFFER d09_05d2', '#define BUFFER message_buffer').replace('\nd09_05d2[0]', '\nmessage_buffer[0]'))

    def test_function_aliases_follow_the_function_name(self):
        self.assertEqual(humanize.rename('ewe_seg4_022d__p03a ewe_seg4_022d'), 'game_random__p03a game_random')

    def test_global_shadowing_rejected_even_through_a_typedef(self):
        source = 'typedef int Index; void f(void) { Index game_players[100]; game_players[0] = 1; }'
        with self.assertRaisesRegex(AssertionError, 'shadowed'):
            humanize.check_global_shadows(source, 'test.C')
        humanize.check_global_shadows(source.replace('game_players', 'nearby_indices'), 'test.C')

    def test_dependency_pruning_keeps_live_types_and_struct_tags(self):
        source = 'typedef int DeadBase; typedef DeadBase DeadAlias; typedef struct live { int n; } Live; struct live value;'
        text, count = humanize.prune_unused_typedefs(source)
        self.assertEqual(count, 2)
        self.assertNotIn('Dead', text)
        self.assertIn('struct live { int n; }', text)
        self.assertIn('struct live value;', text)

    def test_offsets_respect_pack_arrays_nested_types_and_function_pointers(self):
        source = '#pragma option -a-\ntypedef struct { char name[3]; double value; } Entry;\ntypedef struct { Entry rows[2]; void (far *handler)(void); int a, b; } Table;\n'
        result, count = humanize.annotate_structs(source, SimpleNamespace(p=SimpleNamespace(header_text='')))
        self.assertEqual(count, 6)
        for member, offset in [('name', '00'), ('value', '03'), ('rows', '00'), ('handler', '16'), ('a', '1A'), ('b', '1C')]:
            self.assertIn(f'{member} /* +0x{offset} */', result)

    def test_offsets_respect_word_alignment(self):
        source = '#pragma option -a\ntypedef struct { char a; int b; char c; } Aligned;\ntypedef struct { Aligned entry; int tail; } Outer;\n'
        result, count = humanize.annotate_structs(source, SimpleNamespace(p=SimpleNamespace(header_text='')))
        self.assertEqual(count, 5)
        self.assertIn('b /* +0x02 */', result)
        self.assertIn('tail /* +0x06 */', result)

    def test_generated_sources_pass(self):
        functions, members = verify.check_sources(HERE)
        self.assertEqual(functions, len(humanize.FUNCTIONS))
        self.assertGreater(members, 500)

    def check_source_tamper(self, change, reason):
        report = (HERE / 'HUMANIZE.JSON').read_text()
        unit = next(iter(json.loads(report)['token_sha256']))
        with tempfile.TemporaryDirectory(prefix='.editorial-test-', dir=HERE) as directory:
            directory = Path(directory)
            (directory / 'HUMANIZE.JSON').write_text(report)
            (directory / unit).write_text(change((HERE / unit).read_text('latin1')), encoding='latin1')
            with self.assertRaisesRegex(AssertionError, reason):
                verify.check_sources(directory)

    def test_post_generation_expression_edits_fail_the_audit(self):
        self.check_source_tamper(lambda t: t + '\nint changed = 7;\n', 'tokens changed')

    def test_missing_offset_fails_even_when_tokens_are_identical(self):
        self.check_source_tamper(lambda t: t.replace(' /* +0x00 */', '', 1), 'member offsets')

    def test_missing_function_comment_fails_even_when_tokens_are_identical(self):
        self.check_source_tamper(lambda t: t.replace('Original address:', 'Address:', 1), 'address block')


class FunctionDiffExitStatus(unittest.TestCase):
    def check_diff(self, candidate, publics):
        # Synthetic images keep this negative test independent of game assets.
        def image(data):
            return SimpleNamespace(segs=[{}, dict(n=2, size=2, data=data)], rels=[])
        project = SimpleNamespace(objects=[dict(code=(2, 0, 2))], stubbed=set(), in_object=lambda o, s, a: s == 2)
        with tempfile.TemporaryDirectory(prefix='.fdiff-test-', dir=HERE) as directory:
            directory = Path(directory)
            (directory / 'FUNCTIONS.JSON').write_text('{"game_function":[2,0]}')
            with patch.object(fdiff, 'HERE', directory), patch.object(fdiff, 'load', return_value=(image(b'ab'), image(candidate), publics)), patch.object(fdiff.prepare, 'Project', return_value=project), patch.object(sys, 'argv', ['fdiff.py']), contextlib.redirect_stdout(io.StringIO()):
                return fdiff.main()

    def test_identical_function_passes(self):
        self.assertEqual(self.check_diff(b'ab', {(2, 0): '_game_function'}), 0)

    def test_byte_difference_fails(self):
        self.assertEqual(self.check_diff(b'ac', {(2, 0): '_game_function'}), 1)

    def test_missing_function_fails(self):
        self.assertEqual(self.check_diff(b'ab', {}), 1)


if __name__ == '__main__':
    unittest.main()
