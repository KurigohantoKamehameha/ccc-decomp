#!/bin/bash
set -e
INST=${1:?usage: get_tools.sh ProDGforPSPv1_4_1.exe}
T=${CCC_TOOLS:-$HOME/ccc-tools}
mkdir -p "$T/snc" "$T/x"
command -v 7z >/dev/null || { echo "install 7zip first (sudo pacman -S 7zip, or p7zip on older systems)"; exit 1; }
7z x -y -o"$T/x" "$INST" >/dev/null
for f in "$T"/x/*; do
  b=$(basename "$f")
  n=${b%.*}
  case "$n" in
    psp*.exe|psp*.dll|demangle.dll|snarl.exe|snbin.exe|make.exe|BlankElf.exe) cp "$f" "$T/snc/$n";;
  esac
  case "$b" in
    psp*.exe|psp*.dll|demangle.dll) cp "$f" "$T/snc/$b";;
  esac
done
rm -rf "$T/x"
ls "$T/snc/pspsnc.exe" >/dev/null
if [ ! -x "$T/wibo" ]; then
  url=$(curl -sSL https://api.github.com/repos/decompals/wibo/releases/latest | python3 -c '
import json, sys
a = [x["browser_download_url"] for x in json.load(sys.stdin)["assets"]]
pick = [u for u in a if u.rsplit("/", 1)[1] in ("wibo", "wibo-x86_64", "wibo-i686")]
pick += [u for u in a if "linux" in u.lower() and not u.endswith((".zip", ".tar.gz", ".sha256"))]
print(pick[0] if pick else "")')
  [ -n "$url" ] || { echo "could not find a wibo release asset; download wibo by hand to $T/wibo"; exit 1; }
  curl -sSL -o "$T/wibo" "$url"
  chmod +x "$T/wibo"
fi
echo "export CCC_SNC=$T/snc CCC_WIBO=$T/wibo"
