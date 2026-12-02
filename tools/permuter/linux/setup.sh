#!/bin/bash
# One-time setup on a Linux PC (tested shape: Arch/CachyOS, also Debian/Ubuntu).
# Needs: git, python3, curl, ar (binutils), tar with zstd. Uses $CCC_PERM (default ~/ccc-perm).
# You provide: SNC (folder with pspsnc.exe, from decompme/compilers psp/snc) in $CCC_SNC,
#              and a 32-bit-capable wibo binary in $CCC_WIBO (github.com/decompals/wibo releases).
set -e
P=${CCC_PERM:-$HOME/ccc-perm}; mkdir -p "$P"/bin "$P"/t && cd "$P"
[ -d permuter ] || git clone -q --depth 1 https://github.com/simonlindholm/decomp-permuter permuter
[ -d venv ] || python3 -m venv venv
venv/bin/pip install -q pycparser toml Levenshtein rabbitizer pyelftools
if command -v mips-linux-gnu-objdump >/dev/null && command -v mips-linux-gnu-as >/dev/null; then
  ln -sf "$(command -v mips-linux-gnu-objdump)" bin/mips-linux-gnu-objdump
  ln -sf "$(command -v mips-linux-gnu-as)" bin/mips-linux-gnu-as
elif [ ! -x bu/usr/bin/mips-linux-gnu-objdump ]; then
  # no system MIPS binutils: unpack Ubuntu's cross build (works on other distros too)
  mkdir -p bu && cd bu
  curl -sSLO http://archive.ubuntu.com/ubuntu/pool/universe/b/binutils-mipsen/binutils-mips-linux-gnu_2.38-1ubuntu1cross2_amd64.deb
  ar x binutils-mips-linux-gnu_*.deb && tar xf data.tar.* && cd ..
  for t in objdump as; do
    printf '#!/bin/bash\nLD_LIBRARY_PATH=%s exec %s "$@"\n' "$P/bu/usr/lib/x86_64-linux-gnu" "$P/bu/usr/bin/mips-linux-gnu-$t" > bin/mips-linux-gnu-$t
    chmod +x bin/mips-linux-gnu-$t
  done
fi
: "${CCC_SNC:?set CCC_SNC to the folder that has pspsnc.exe}" "${CCC_WIBO:?set CCC_WIBO to the wibo binary}"
printf 'int f(int a){return a+1;}\n' > t/x.cpp
( cd t && TMPDIR="$P/t" "$CCC_WIBO" "$CCC_SNC/pspsnc.exe" -O2 -c x.cpp -o x.o ) && bin/mips-linux-gnu-objdump -d t/x.o | grep -q jr && echo "setup OK"
