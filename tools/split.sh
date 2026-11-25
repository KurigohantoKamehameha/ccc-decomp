#!/bin/sh
# Regenerate asm/ and the linker script from bin/jp_dump.bin. Run from the repo root.
set -e
python3 tools/relocate.py bin/jp_dump.bin bin/jp_image.bin
rm -rf asm assets fate_main.ld build/undefined_*_auto.txt
python3 -m splat split ccc.yaml
# upstream GNU as has no VFPU: emit those instructions as .word
python3 tools/fix_asm.py asm/0.s asm/data/*.s
# the BSS starts on its own 0x40 boundary in the original (0x08A2D600), not right after .data
sed -i 's/^    \.fate_main_bss (NOLOAD) : SUBALIGN(4)/    .fate_main_bss 0x08A2D600 (NOLOAD) : SUBALIGN(4)/' fate_main.ld
