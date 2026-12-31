"""Compiles the port's own code for a 64-bit machine, without linking, and lists what would not survive it.

usage: python3 port/tools/check_portable.py BUILD_FOLDER [--bytes] [--game]

--bytes also lists the places that read numbers straight from memory, which depend on the byte order.
--game counts the places in the game's own code instead, by folder.
"""

import collections
import json
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PORT = Path(__file__).resolve().parent.parent
FLAGS = ["-m64", "-fsyntax-only", "-Wpointer-to-int-cast", "-Wint-to-pointer-cast"]
WITH_VALUE = {"-o", "-MF", "-MT"}
WITHOUT = {"-MD", "-m32", "-c"}


GAME = PORT.parent / "src"


def commands(build, folder=PORT):
    out = subprocess.run(["ninja", "-C", str(build), "-t", "compdb"], capture_output=True, text=True, check=True).stdout
    seen = set()
    for entry in json.loads(out):
        path = Path(entry["file"]).resolve()
        if path.suffix in (".c", ".cpp") and folder in path.parents and PORT / "tests" not in path.parents and " -c " in entry["command"] and path not in seen:
            seen.add(path)
            yield path, entry["directory"], shlex.split(entry["command"])


def check(path, folder, command, flags):
    compiler = "g++" if path.suffix == ".cpp" else "gcc"
    arguments, words = [], iter(command[1:])
    for word in words:
        if word in WITH_VALUE:
            next(words, None)
        elif word not in WITHOUT:
            arguments.append(word)
    # The 64-bit builds compile the game as C++17 (GAME_CXX_STANDARD in CMakeLists.txt).
    if compiler == "g++":
        flags = flags + ["-std=gnu++17"]
    run = subprocess.run(["/usr/bin/" + compiler] + arguments + flags, cwd=folder, capture_output=True, text=True)
    return re.findall(r"^(\S+?):(\d+):\d+: (?:fatal )?(?:error|warning): (.*)$", run.stderr, re.M)


def count_game(build):
    jobs = list(commands(build, GAME))
    places = set()
    # The build hides all warnings of this code.
    flags = FLAGS + ["-Wno-overflow"]
    with ThreadPoolExecutor() as pool:
        for job, result in zip(jobs, pool.map(lambda j: check(j[0], j[1], [w for w in j[2] if w != "-w"], flags), jobs)):
            for file, line, text in result:
                name = Path(job[1], file).resolve()
                if GAME in name.parents and re.search("integer|precision", text):
                    places.add((name, line))
    folders = collections.Counter(name.relative_to(GAME).parts[0] for name, _ in places)
    for folder, count in folders.most_common():
        print(f"{count:5} {folder}")
    print(f"{len(places)} lines in {len({name for name, _ in places})} of {len(jobs)} files keep pointers in 32-bit numbers")


def raw_pointers():
    """The game's own tables hold 4-byte REF, which a plain pointer in a declaration of the port would read as 8 bytes."""
    for path in sorted((PORT / "compat").glob("*.c*")):
        for number, text in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            if re.match(r"\s*extern [^(]*\*[^(]*;", text):
                yield path, number, "a pointer of the game has to be REF"


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    if "--game" in sys.argv:
        return count_game(Path(sys.argv[1]))
    flags = FLAGS + (["-Wcast-align=strict"] if "--bytes" in sys.argv else [])
    found = collections.OrderedDict()
    count = 0
    for path, folder, command in commands(Path(sys.argv[1])):
        count += 1
        for file, line, text in check(path, folder, command, flags):
            found[(file, int(line), text)] = True
    for path in sorted(PORT.glob("psp/*.[ch]")):
        if path.name in ("address.h", "memory.c"):
            continue
        for number, line in enumerate(path.read_text().splitlines(), 1):
            if "uintptr_t" in line:
                found[(str(path), number, "an address changed by hand, use address.h")] = True
    for path, number, text in raw_pointers():
        found[(str(path), number, text)] = True
    for file, line, text in found:
        name = Path(folder, file).resolve()
        print(f"{name.relative_to(PORT.parent) if PORT.parent in name.parents else name}:{line}: {text}")
    print(f"{count} files checked, {len(found)} places")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
