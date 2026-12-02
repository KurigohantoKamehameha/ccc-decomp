#!/bin/sh
set -e
python3 tools/relocate.py bin/jp_dump.bin bin/jp_image.bin
rm -rf asm assets linker
python3 -m splat split ccc.yaml
python3 tools/fix_asm.py asm/0.s asm/data/*.s
sed -i 's/^    \.fate_main_bss (NOLOAD) : SUBALIGN(4)/    .fate_main_bss 0x08A2D600 (NOLOAD) : SUBALIGN(4)/' linker/fate_main.ld
