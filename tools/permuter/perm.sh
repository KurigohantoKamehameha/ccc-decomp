#!/bin/bash
# usage: perm.sh FUNC_DIR [permuter args...]   (dir from tools/permprep.py, under D:\CCC\perm)
T=$HOME/mnt/CCC/tools
bash $T/permsetup.sh >/dev/null
export PATH=$HOME/w/bin:$PATH
D="$1"; shift
W=$HOME/w/run/$(basename "$D"); mkdir -p $W
cp "$D"/base.c "$D"/settings.toml $W/
cp $T/perm_compile.sh $W/compile.sh; chmod +x $W/compile.sh
mips-linux-gnu-as -EL -mips2 -32 -o $W/target.o "$D"/target.s
cd $HOME/w/permuter && python3 permuter.py $W "$@"
