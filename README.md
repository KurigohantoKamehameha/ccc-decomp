# ccc-decomp

Work-in-progress reverse engineering / decompilation of **Fate/Extra CCC** (PSP, NPJH50505).

The 4:3 display patch that started here now lives in its own repository:
[ccc-4x3](https://github.com/KurigohantoKamehameha/ccc-4x3). Its development history (test
builds 1-23) is in this repository's git log and in `docs/NOTES.md`.

- Base target: original Japanese EBOOT (decrypted). The English fan translation is treated as a separate layer.
- No game code, binaries or assets are stored in this repository. You must supply your own dump in `bin/`.

## Status

- **Matching build:** the whole module is split into assembly with
  [splat](https://github.com/ethteck/splat) (6.8k functions, 16.5k data labels) and reassembles into a
  byte-identical EBOOT (`tools/build.py` prints `OK`).
- **Compiler:** not identified yet (see `docs/NOTES.md`). Until it is, decompiled C can only be
  functionally equivalent, not byte-matching.

## Setup

Needs Python 3, `mips-linux-gnu` binutils (and gcc for C), and your own decrypted JP EBOOT
(PPSSPP: *Developer tools → Dump decrypted EBOOT.BIN on game boot*). No game code, binaries,
assets or generated assembly are stored in this repository.

```
pip install "splat64[mips]" rabbitizer
mkdir bin && cp <your NPJH50505_EBOOT.BIN> bin/jp_dump.bin   # sha1 ea74f1ccea0b42c416930a92781ad42ae6603a99
tools/split.sh                        # relocate + split into asm/ (about 30 s)
python3 tools/build.py --eboot build/EBOOT.BIN   # assemble, link, compare -> OK
```

## Layout

- `ccc.yaml` — splat configuration (segments of the FATE_MAIN module)
- `symbols/symbol_addrs.txt` — names given to addresses (fed to splat); `symbols/jp.txt` — notes
- `tools/relocate.py` — applies the PRX relocations (the image as loaded at 0x08804000) and undoes them
- `tools/fix_asm.py` — rewrites VFPU instructions and NaN constants as raw words for GNU as
- `tools/disasm.py`, `tools/prx.py`, `tools/scan_refs.py` — quick inspection helpers

See `docs/NOTES.md` for findings.
