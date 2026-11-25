#!/bin/bash
# Rebuilds the permuter environment in the VM home (it may not survive between sessions).
set -e
T=$HOME/mnt/CCC/tools
mkdir -p $HOME/w && cd $HOME/w
[ -x wibo ] || { cp $T/wibo wibo; chmod +x wibo; }
[ -d permuter ] || git clone -q --depth 1 https://github.com/simonlindholm/decomp-permuter permuter
if [ ! -x bu/usr/bin/mips-linux-gnu-objdump ]; then
  curl -sSLO http://archive.ubuntu.com/ubuntu/pool/universe/b/binutils-mipsen/binutils-mips-linux-gnu_2.38-1ubuntu1cross2_amd64.deb
  dpkg -x binutils-mips-linux-gnu_2.38-1ubuntu1cross2_amd64.deb bu
fi
mkdir -p bin
for t in objdump as; do
  printf '#!/bin/bash\nLD_LIBRARY_PATH=%s exec %s "$@"\n' "$HOME/w/bu/usr/lib/x86_64-linux-gnu" "$HOME/w/bu/usr/bin/mips-linux-gnu-$t" > bin/mips-linux-gnu-$t
  chmod +x bin/mips-linux-gnu-$t
done
python3 -c "import pycparser, toml, Levenshtein" 2>/dev/null || pip install -q pycparser toml Levenshtein rabbitizer pyelftools
echo ready
