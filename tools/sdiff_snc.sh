#!/bin/bash
# sdiff.sh FUNC SRCFILE [flags]  -- compile with SNC and show target vs ours side by side
F=$1; S=$2; FL=${3:--O2}; ext=${EXT:-cpp}
cp "$S" /opt/sncw/sd.$ext
cd /opt/sncw && TMPDIR=/opt/snct /opt/wibo /opt/snc/pspsnc.exe $FL -c sd.$ext -o sd.o 2>&1 | grep -i error | head -3
mips-linux-gnu-objdump -d --no-show-raw-insn sd.o | sed -n "/<$F>:/,/^$/p" | tail -n +2 | awk '{$1=""; print}' | sed 's/^ //' > /opt/sncw/ours.txt
bash /tmp/s.sh $F | tr ';' '\n' | grep -vE "^(nc_|func_|ng |== |[0-9A-F]+:)" | sed 's/^ *//' > /opt/sncw/tgt.txt
paste -d'|' /opt/sncw/tgt.txt /opt/sncw/ours.txt | awk -F'|' '{printf "%-42s | %s\n", $1, $2}'
