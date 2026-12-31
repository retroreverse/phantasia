# Phantasia (`EWEPNT.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Phantasia! |
| **DLL / Binary ID(s)** | `EWEPNT.DLL` |
| **Version(s)** | v0.3 Beta (1995-06-28, MBBS 6.x / WG 3.x NT port) |
| **DOS Platform** | Yes (BC++ 3.0 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32 port) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0, 128,160 bytes) |
| **NT Byte-Exact** | N/A (Clean NT Port, 69,632 bytes) |
| **Humanization** | Full (Paladine-polished) |
| **Source Unification** | DOS whole-DLL byte-exact (`dos/`) + Worldgroup 3.x NT port (`nt/`) |
| **Support Utilities** | None |

## Build & Verification

```bash
RETRO_WORKSPACE=/path/to/workspace python3 build.py                 # build & verify all targets (DOS + NT)
RETRO_WORKSPACE=/path/to/workspace python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
RETRO_WORKSPACE=/path/to/workspace python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
```

- **DOS:** Builds `dos/EWEPNT.DLL` (128,160 bytes, SHA-256 `aed479d16f8b2058ba7dc1498c72b5bf19f3cd07f094a4e2b3badb74c7c6735f`) using Borland C++ 3.0 / TLINK 5.0 and verifies `cmp -s` exit 0 against the original binary.
- **NT:** Builds `nt/out/EWEPNT.DLL` (69,632 bytes, exporting `_init__ewepntmod`) using Borland C++ 5.0 (`BCC32` + `TLINK32`) and Worldgroup 3.x NT SDK headers/libraries. Native Windows build script provided in `nt/BUILD.BAT`.

See `RELEASE_NOTES.md` for full Worldgroup 3.x NT porting notes, asset manifest, and installation instructions.

## Known Original Bugs & DOS/NT Notes

> Preserved verbatim in `dos/` to maintain byte-exactness (`cmp -s` exit 0) against the original binary.

- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Build:*
    - Source audit: zero data/string/label placeholders and old function names; 112 descriptions.
    - Regression suite: 13 tests pass.

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
