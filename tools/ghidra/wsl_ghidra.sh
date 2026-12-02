#!/bin/bash
# One-shot Ghidra headless analysis of the game image with the Allegrex module (runs in WSL).
# usage (inside WSL): CCC_DIR=/mnt/d/CCC bash tools/ghidra/wsl_ghidra.sh [OUTDIR]
# CCC_DIR holds ghidra/{ghidra.zip,allegrex.zip,jdk.tgz} and ghidra_in/ (from tools/ghidra/mkinputs.py).
# Output: OUTDIR/sigs.txt (recovered signatures) and OUTDIR/c/<func>.c (decompiled C), log in OUTDIR/log.txt.
set -e
D=${CCC_DIR:-/mnt/d/CCC}; G=$HOME/ghidra; IN=${GHIDRA_IN:-$D/ghidra_in}; OUT=${1:-$D/ghidra_out}
mkdir -p $G && cd $G
if [ ! -x jdk/bin/java ]; then echo "unpacking JDK"; mkdir -p jdk && tar xzf $D/ghidra/jdk.tgz --strip-components=1 -C jdk; fi
if [ ! -d ghidra_12.2_PUBLIC ]; then echo "unpacking Ghidra"; if command -v unzip >/dev/null; then unzip -q $D/ghidra/ghidra.zip; else python3 -c "import zipfile; zipfile.ZipFile('$D/ghidra/ghidra.zip').extractall('.')"; fi; find ghidra_12.2_PUBLIC -path "*os/linux_x86_64/*" -type f -exec chmod +x {} +; chmod +x ghidra_12.2_PUBLIC/support/* ghidra_12.2_PUBLIC/ghidraRun ghidra_12.2_PUBLIC/GPL/*/os/linux_x86_64/* ghidra_12.2_PUBLIC/Ghidra/Features/Decompiler/os/linux_x86_64/* 2>/dev/null || true; fi
if [ ! -d ghidra_12.2_PUBLIC/Ghidra/Extensions/ghidra-allegrex ]; then python3 -c "import zipfile; zipfile.ZipFile('$D/ghidra/allegrex.zip').extractall('ghidra_12.2_PUBLIC/Ghidra/Extensions')"; fi
export JAVA_HOME=$G/jdk PATH=$G/jdk/bin:$PATH
MEM=$(awk '/MemTotal/{printf "%d", $2/1024/1024*0.6}' /proc/meminfo); [ "$MEM" -lt 2 ] && MEM=2
sed -i "s/^MAXMEM=.*/MAXMEM=${MEM}G/" ghidra_12.2_PUBLIC/support/analyzeHeadless
sed -i "s#^JAVA_HOME_OVERRIDE=.*#JAVA_HOME_OVERRIDE=$G/jdk#" ghidra_12.2_PUBLIC/support/launch.properties
unset JAVA_TOOL_OPTIONS _JAVA_OPTIONS
cp $IN/scripts/*.java $G/
rm -rf $G/proj && mkdir -p $G/proj $OUT
echo "$(date +%T) analysing (this takes a while; leave the window open)"
ghidra_12.2_PUBLIC/support/analyzeHeadless $G/proj ccc -import $IN/jp_image.bin \
  -loader BinaryLoader -loader-baseAddr 0x08804000 -processor Allegrex:LE:32:default \
  -scriptPath $G -preScript ImportFuncs.java $IN/funcs.txt -preScript SetOpts.java -preScript ApplyProtos.java $IN/protos.txt \
  -postScript ExportDecomp.java $OUT -max-cpu $(nproc) > $OUT/log.txt 2>&1 || true; grep -E "ImportFuncs|ApplyProtos|ExportDecomp|ERROR" $OUT/log.txt | tail -5
echo "$(date +%T) done: $(ls $OUT/c 2>/dev/null | wc -l) functions decompiled"
