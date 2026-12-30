# Phantasia (`EWEPNT.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Phantasia |
| **DLL / Binary ID(s)** | `EWEPNT.DLL` |
| **Version(s)** | MBBS 6.x |
| **DOS Platform** | Yes (BC++ 3.0 NE16) |
| **NT Platform** | No |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | N/A |
| **Humanization** | Full (Paladine-polished) |
| **Source Unification** | DOS whole-DLL Paladine-humanized byte-exact (`dos/`, `EWEPNT.DLL`) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Build:*
    - Source audit: zero data/string/label placeholders and old function names; 112 descriptions,
    - Regression suite: 13 tests pass.

