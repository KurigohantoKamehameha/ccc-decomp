# ccc-decomp

Work-in-progress reverse engineering / decompilation of **Fate/Extra CCC** (PSP, NPJH50505).

The 4:3 display patch that started here now lives in its own repository:
[ccc-4x3](https://github.com/KurigohantoKamehameha/ccc-4x3). Its development history (test
builds 1-23) is in this repository's git log and in `docs/NOTES.md`.

- Base target: original Japanese EBOOT (decrypted). The English fan translation is treated as a separate layer.
- No game code, binaries or assets are stored in this repository. You must supply your own dump in `bin/`.

## Setup
```
mkdir bin
cp <your decrypted JP EBOOT> bin/jp_dump.bin   # sha1 ea74f1ccea0b42c416930a92781ad42ae6603a99
pip install rabbitizer
python3 tools/scan_refs.py bin/jp_dump.bin
```

See `docs/NOTES.md` for findings so far.
