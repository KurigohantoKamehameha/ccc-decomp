#!/bin/bash
set -e
T=/mnt/d/CCC/tools
sudo apt-get update -q
sudo apt-get install -y -q git binutils-mips-linux-gnu python3-pycparser python3-toml
sudo apt-get install -y -q python3-levenshtein || true
mkdir -p ~/ccc && cd ~/ccc
[ -d permuter ] || git clone -q --depth 1 https://github.com/simonlindholm/decomp-permuter permuter
rm -rf snc && cp -r $T/snc snc && cp $T/wibo wibo && chmod +x wibo
cat > compile.sh <<'EOS'
#!/bin/bash
IN="$1"; OUT="$3"
TMP=$(mktemp --suffix=.c)
{ printf 'extern "C" {\n'; cat "$IN"; printf '\n}\n'; } > "$TMP"
~/ccc/wibo ~/ccc/snc/pspsnc.exe -O2 -Xc=cp -c "$TMP" -o "$OUT" >/dev/null 2>&1
R=$?; rm -f "$TMP"; exit $R
EOS
chmod +x compile.sh
printf 'int f(int a){ return a + 1; }\n' > /tmp/t.c
./compile.sh /tmp/t.c -o /tmp/t.o && mips-linux-gnu-objdump -d /tmp/t.o | grep -q addiu && echo "SETUP OK: compiler and objdump work"
