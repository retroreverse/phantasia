# Release Notes — Phantasia! v0.3 Beta — Worldgroup 3.x NT Port (`EWEPNT.DLL`)

## What's Fixed / New in This Release

- **New Worldgroup 3.x NT Port:** Added a native 32-bit Worldgroup 3.x NT build of `EWEPNT.DLL` (69,632 bytes, exporting `_init__ewepntmod`) using Borland C++ 5.0 (`BCC32` + `TLINK32`) along with `nt/build.py`, `nt/BUILD.BAT`, `nt/EWEPNT.DEF`, `nt/phant_nt.h`, `nt/wg3_compat.c`, and NT-ported translation units (`nt/D09.C`, `nt/E2.C`–`nt/E6D.C`).
- **Freshly Compiled Message Catalog:** Built `EWEPNT.MCV` (32,965 bytes) from the original `EWEPNT.MSG` using `WGSMSX.EXE`.
- **Untouched Byte-Exact DOS Build:** `dos/` remains 100% untouched and continues to rebuild the original MajorBBS 6.x DOS `EWEPNT.DLL` (128,160 bytes, `cmp -s` exit 0, SHA-256 `aed479d16f8b2058ba7dc1498c72b5bf19f3cd07f094a4e2b3badb74c7c6735f`).

## DOS vs NT Behavioral & Compatibility Choices

- **256-Line+ Safety:** Phantasia allocates per-channel state dynamically via `alczer()` using `nterms` (now 32-bit `UINT` on NT, eliminating the 16-bit `unsigned` overflow above 163 lines) and never indexes a fixed `user[]` array. `active_monsters` is sized to `max(nterms, 100) * 128` so `copy_monster_name()` cannot read out of bounds on servers with fewer than 100 channels.
- **Native Worldgroup 3.x NT Struct ABI:** Uses real Worldgroup 3.x NT `struct module`, `struct user` (`usrptr->state`, `usrptr->substt`, `usrptr->flags & INJOIP`), and `struct usracc` (`usaptr->userid`, `usaptr->flags & HASMST`) with `-a4` alignment, replacing DOS raw struct-offset casts.
- **Exact Packed On-Disk Record Layouts:** All Phantasia database and binary file structs are 1-byte packed (`#pragma pack(push, 1)`) with 16-bit `short` fields and verified by compile-time `sizeof` assertions:
  - `EWEPNTPL.DAT` (`players_database`): **400 bytes** (matches `EWEPNTPL.VIR`)
  - `EWEPNTHG.DAT` (`high_scores_database`): **100 bytes** (matches `EWEPNTHG.VIR`)
  - `monsters` (`monsters_file`): **128 bytes** per template
  - `void` (`void_file`): **18 bytes** (`EW_WORLD`)
  - `RaceTemplate`: **178 bytes**
- **Btrieve / DFA Compatibility:** `nt/wg3_compat.c` maps legacy DOS Btrieve calls (`opnbtv`, `setbtv`, `rstbtv`, `absbtv`, `gabbtv`, `insbtv`, `updbtv`, `delbtv`, `clsbtv`, `obtbtv`, `qrybtv`, `qnpbtv`) to Worldgroup 3.x NT DFA APIs (`dfaOpen`, `dfaSetBlk`, `dfaRstBlk`, `dfaAbs`, `dfaGetAbs`, `dfaInsert`, `dfaUpdate`, `dfaDelete`, `dfaClose`, `dfaAcqLock`, `dfaQuery`, `dfaQueryNP`).
- **NT API & Runtime Fixes:**
  - `phantasia_messages` uses `HMCVFILE` on NT (`FILE *` on DOS).
  - Replaces Borland 16-bit `_ctype[]` bitmask checks with standard `<ctype.h>` `isalnum()` / `isalpha()` / `isspace()`.
  - Guards `fclose(unused_game_file)` and `fclose(void_file)` against `NULL` handles on shutdown (`phantasia_shutdown`).
  - `format_registration()` uses a writable `static char` buffer instead of modifying a string literal.
- **Activation Check Preserved:** `module_registration()` / `format_registration()` in `nt/E6D.C` is preserved verbatim from the original release.

## Built-vs-Copied Asset Manifest (`phantasia-nt-port-nt.zip`)

### Built from Source
| File | Size (bytes) | Origin |
|---|---:|---|
| `EWEPNT.DLL` | 69,632 | Freshly compiled from `nt/D09.C`, `nt/E2.C`–`nt/E6D.C`, `nt/wg3_compat.c` (Borland C++ 5.0 `BCC32` + `TLINK32`) |
| `EWEPNT.MCV` | 32,965 | Freshly compiled from `EWEPNT.MSG` via `WGSMSX.EXE` |

### Copied Unaltered from Original `Phantasia unknown (1995-06-28) DOS.zip` (`EWEPNT.ZIP`)
| File | Size (bytes) | Purpose |
|---|---:|---|
| `EWEPNT.MDF` | 283 | Worldgroup / MajorBBS module definition file |
| `EWEPNT.MSG` | 36,860 | Message & configuration catalog source |
| `EWEPNTHG.VIR` | 2,048 | Virgin Btrieve high scores database template (`EWEPNTHG.DAT`, 100-byte records) |
| `EWEPNTPL.VIR` | 2,048 | Virgin Btrieve players database template (`EWEPNTPL.DAT`, 400-byte records) |
| `MONSTERS.ASC` | 8,343 | Original monster template definitions |
| `EWEPNT.DOC` | 31,667 | Original online user manual (`listing("EWEPNT.DOC", ...)`) |
| `EWEPNT.RLN` | 6,777 | Original release notes |

### Documentation
| File | Purpose |
|---|---|
| `RELEASE_NOTES.md` | This changelog, compatibility notes, manifest, and install guide |

## Sysop Installation

1. Back up any existing `EWEPNT.*` files in your Worldgroup server directory.
2. Unzip `phantasia-nt-port-nt.zip` into your Worldgroup 3.x NT server directory (do not overwrite existing `EWEPNTPL.DAT` or `EWEPNTHG.DAT` files if upgrading an active installation; on a fresh install, ensure `EWEPNTPL.VIR` and `EWEPNTHG.VIR` are in your virgin data directory or copied to `EWEPNTPL.DAT` and `EWEPNTHG.DAT` as required by your setup, and ensure your `monsters` and `void` data files are present).
3. Run Worldgroup Configuration (`WGSETUP` / `CNF`) to verify module options and activation code, then add Phantasia! to your menu tree and restart the BBS.
4. To reproduce the original unmodified DOS shipping binary, check out the frozen `byte-exact-3.0` tag in this Git repository.
