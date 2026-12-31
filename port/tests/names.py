"""Looks for inline functions with the same name but another body in two files of the game.

usage: python3 port/tests/names.py BUILD_FOLDER

GCC keeps them apart (-fno-weak). With other compilers the linker keeps one of them for all files, so every name has to be unique
there. compat.h makes inline functions private for Clang; what is left are the functions inside of classes and templates.
"""

import collections
import re
import subprocess
import sys
from pathlib import Path

FUNCTION = re.compile(r"^[0-9a-f]+ <(\S+)>:$", re.M)


def output(*command):
    return subprocess.run(command, capture_output=True, text=True, check=True).stdout


def bodies(path):
    weak = {line.split()[-1] for line in output("nm", str(path)).splitlines() if " W " in line}
    if not weak:
        return
    parts = FUNCTION.split(output("objdump", "-dr", "--no-show-raw-insn", str(path)))
    for name, text in zip(parts[1::2], parts[2::2]):
        if name in weak:
            # Places inside of the file differ even when the code is the same.
            text = re.sub(r"^\s*[0-9a-f]+:", "", text, flags=re.M)
            yield name, re.sub(r"\b[0-9a-f]+ <[^>]*>", "", text).strip()


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    names = collections.defaultdict(lambda: collections.defaultdict(list))
    for path in sorted(Path(sys.argv[1], "CMakeFiles/ccc_game.dir").rglob("*.cpp.o")):
        for name, text in bodies(path):
            names[name][text].append(path.name[:-2])
    different = {name: texts for name, texts in names.items() if len(texts) > 1}
    for name, texts in sorted(different.items()):
        print(output("c++filt", name).strip())
        for files in texts.values():
            print("   ", ", ".join(files))
    print(f"{len(names)} shared names, {len(different)} with different bodies")
    return 1 if different else 0


if __name__ == "__main__":
    sys.exit(main())
