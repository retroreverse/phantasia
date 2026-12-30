# phantasia-decomp / build/whole-dll — HANDOFF (2026-12-19)

**Status: COMPLETE (2026-12-22). `EWEPNT.DLL` is byte-identical to the original: `cmp -s` exit 0,
all 24 NE segments and the header 0-diff, relocations equal.**

## Build

    cd reconstructions/phantasia-decomp/build/whole-dll
    python3 build.py        # prepare.py (generate) -> RUN.BAT under headless dosbox-staging -> EWEPNT.DLL
    python3 compare.py      # NE segment diff; exit 0 only if identical
    python3 fdiff.py        # per-function diff (segments 2-6), exit 1 on differences
    python3 verify.py       # source style/digests + whole-file SHA/cmp + fdiff
    python3 -m unittest discover -s gen -p 'test_*.py'

Toolchain: Borland C++ 3.0 (`toolchains/bc30`, TLINK 5.0), Phar Lap `c0phdll` + `fpdmy` + `phapi`,
`mathh`. Flags `-c -ml -2 -O1 -W- -k- -K -Z- -d` (`-d` is required: the original merged duplicate
strings; with it the compiler's literal pool comes out as the original's).

## Result (last build)

Reference `research/nextgen-bbs/linux-live/byo-all/phantasia/EWEPNT.DLL` and built `EWEPNT.DLL`:
both 128160 bytes, SHA-256 `aed479d16f8b2058ba7dc1498c72b5bf19f3cd07f094a4e2b3badb74c7c6735f`.
`compare.py`: `identical: True`. No `asm`/`__emit__` in any generated unit; no post-link patching.

## How the data is done (differs from the sibling trees — read before changing)

The module objects with literals (E2-E5, data 7/8/10/11; E6A-E6D, data 12-15) **define their whole data
segment themselves**, as the original source files did: floating-point constants are pooled by
the compiler among the string literals, in source order, so no separate data unit can reproduce
the segment. `prepare.py` marks these with `pool=<offset where the literal pool starts>`;
`gen/wholedll.py` (`pool_definitions`, `pool_literals`) then
- writes every use of a pool address (`dSS_xxxx`, `MK_FP(_DS,n)`) as the literal again
  (text, or the number if the shard declared it `float`/`double`);
- defines the leading initialised data (module block, command table, pointer tables) in the
  code unit, each placed ahead of the first function whose literals follow its strings;
- leaves `images=[...]` ranges alone: the compiler emits the initialiser images of local arrays.

A typed data unit remains for segment 9 only (`D09.C`).
Naming FP constants as data objects was tried and rejected: BC reorders expressions when a
constant becomes a variable (42 functions changed).

No hex byte arrays remain (2026-12-22): the race table `race_templates[7]` is `RaceTemplate`
with doubles throughout, and `region_messages` is `int [4][4]` (message numbers 80-95, from `data_hints`).
`gen/datafmt.py` used to reject every declaration holding a `double` (it compared the kind names
`flt` and `float`); that is fixed.

`prepare.py` `source_edits`: part01 module block typed as `EW_MODULE`; part04 `ewe_seg5_0518`
cases 16/14 `goto ordinary` (the original wrote the `+ 0.5` attack once — pool order proves it).

## Code segment 6

`seg6/part05.c` + `seg6/part05_map.json`: four source files, one object each (`SEG6_OBJECT`),
17 functions (the earlier count of 16 took `12e7` and the timer routine `130f` for one).

| object | code 6: | data (pool at) | functions |
|---|---|---|---|
| E6A | 0000-114B | 12 (8) | 0000 0059 019e 02e3 040b 0413 0608 0753 07d1 |
| E6B | 114B-12E7 | 13 (0) | 114b 11a3 1228 |
| E6C | 12E7-17CE | 14 (0) | 12e7 130f 1387 |
| E6D | 17CE-1937 | 15 (0x10) | 17ce 183e |

What it took:
- `114b` is plain `-O1`: `i`, `start` and `n` are `unsigned` (with `int` the compiler reorders the
  pointer addition). `11a3` needs `-Og` (`#pragma option -Og` around it) and `if (!*s)`. No other
  function needs an option of its own.
- `-O` options are positional: `-Og -Oc` is not `-Oc -Og`; put `-Og` last.
- BC 3.0 rejects a preprocessor directive directly after a true `#if` ("Illegal character '#'"):
  a declaration goes first.
- Data 15's trailing zero is written as `"        \0"`; the original may have had something else.
- Field names in `EW6_PLAYER`/`EW6_MONSTER` are inferred from use, not recovered.
- Generator changes: `gen/wholedll.py` takes `float`/`double` variables in a pool object's own
  data; `prepare.py` checks function coverage per object where a segment holds several.

Tools: `tools/grid.py N SRC.c --toggle='-Og -Oc' [--defs 'V=1;V=2'] [--show]` compiles a source under
every option/define combination and ranks it per function. `tools/m6.py N` compares one
unlinked object: OK for 13 and 15; for 12 and 14 it reports DIFF at far-data and call operands that
only the linker fills in, so judge those with `compare.py`.

Not committed (by instruction). `src/`, the reference DLL, sibling trees and toolchains were only read.


## Paladine-blended humanization (2026-12-22)

`prepare.py` now calls `gen/humanize.py` after the layout-sensitive generator finishes.
Its reviewed address-to-domain tables rename identifiers without touching string contents,
expressions, literal order, calling conventions, packing or pragma order. The function
manifest and export definition receive the same names. Keep editorial changes in this pass;
edits to generated `.C` files are overwritten on the next prepare/build.

Names follow the surviving game uses: the race rolls, sorted command/help table, shop stock,
character titles, catalog messages 80-95 and corresponding region names, player/monster
storage, file handles and combat state. The message catalog remains an external BYO asset.
Names are inferred from behavior, not claimed as recovered original identifiers. The two
unread global slots and write-only fields are explicitly labeled unused; no `unk_0xNN`
field remains. Registration routines and their data retain the original behavior; no table
contents are reproduced in this handoff.

| Active generated sources | Before | After |
|---|---:|---:|
| `dNN_*` distinct data names | 42 | 0 |
| `dNN_*` data-name uses | 768 | 0 |
| `s_*` string-name uses | 0 | 0 |
| `loc_*` labels | 0 | 0 |
| `unk_0xNN` fields | 0 | 0 |
| Address-named game function definitions | 112 | 0 |
| Function blocks ending in `Original address: SS:OOOO.` | 0 | 112 |
| Struct members with computed `+0xNN` comments | 0 | 566 |

All 112 game functions now have snake_case domain names and short author-voice descriptions.
The five library entries in `FUNCTIONS.JSON` remain library names. The two ordinary-attack
gotos are retained and explained with `(sic)`: sharing the expression is required for literal
pool order. Comments also mark the unsigned wrapping indices, the `-Og` word scanner,
legacy formatting/lifetime behavior, and other documented compiler constraints. No inline
assembly, `__emit__`, post-link patch, or raw hex run was introduced.

The editorial pass removes 755 unused typedefs left by shard context and literal pooling.
It retains types referenced by live declarations, expressions, macros or struct tags.
A backup/dead-copy filename inventory found no preexisting backup files to prune. The
standalone analysis tools, disassembly notes and reusable `tools/s6` scratch inputs remain:
`tools/m6.py` and `dos.py` generate/use the scratch inputs. No preexisting file was removed.
Two temporary editorial build logs were deleted after an `rg` check found zero build/verify
script references. `baseline-build.log`, `clean-rebuild.log` and `clean-compare.log` retain
verification evidence.

### Verification and the naming blind spot

The first naming pass exposed a collision between a new global player-array name and an
existing local index array. A successful compile alone did not catch the semantic change.
The global is now `game_players`, and generation permanently rejects new global/local name
collisions. Every generated unit receives a significant-token digest after the reviewed
renames and unused-type pruning; adding comments/offset annotations must leave those tokens
unchanged. `verify.py` checks these digests, recomputes every member offset, checks all
function blocks, rejects placeholder names, unreviewed gotos and raw byte/assembly escapes,
and requires both the recorded whole-file digest and `cmp -s` exit 0. `build.py` now runs
this audit before reporting success. `fdiff.py` previously printed differences without a
failing exit status; it now exits 1 for a missing/different function. Thirteen regression
tests cover renaming around literals/macros, alias spelling, shadowing, live-type pruning,
packed/aligned layouts and negative source/function-diff cases.

Final verification explicitly deleted all 9 generated `.C` files, 9 `.OBJ` files, the built
`.DLL` and `.MAP` before running `python3 build.py`:

- Baseline clean build: exit 0; `cmp -s` exit 0.
- Final full clean rebuild: exit 0; DOSBox exit 0; TLINK exit 0; zero warnings/errors.
- Built/reference size: 128160 bytes each.
- Built/reference SHA-256: `aed479d16f8b2058ba7dc1498c72b5bf19f3cd07f094a4e2b3badb74c7c6735f`.
- `cmp -s`: exit 0. `compare.py`: exit 0, identical header and all 24 segments/relocation sets.
- `fdiff.py`: exit 0, `0 of 117 functions differ in size or bytes` (112 game functions checked).
- Source audit: zero data/string/label placeholders and old function names; 112 descriptions,
  566 annotated members; only the two documented gotos.
- Regression suite: 13 tests pass.

All edits remain within `build/whole-dll`; no commits or pushes were made.
