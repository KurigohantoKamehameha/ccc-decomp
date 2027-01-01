#!/usr/bin/env python3
"""Find calls that go wrong on Apple's ARM processors.

There the arguments that do not fit into registers, from the ninth on, take only as much of the stack as their type needs, and the
variable ones of functions like printf always go there. So a declaration must have the sizes of the function itself, and "..." where it
has one. Other systems forgive both. The check lets Clang write its typed form of every file and compares calls with functions.

usage: check_stack_calls.py BUILD_FOLDER      (a configured and built 64-bit port that uses Clang, such as build/port/linux-arm64-test)
"""
import concurrent.futures
import json
import os
import re
import subprocess
import sys
import tempfile

REGISTERS = 8
SIZES = {"i32": 4, "float": 4, "i16": 2, "i8": 1, "i1": 1}
PRINTERS = {"printf", "fprintf", "sprintf", "snprintf", "sscanf", "fscanf", "open", "fcntl", "ioctl"}


def split(text):
    """The parts of a list, without cutting inside brackets."""
    depth, parts, part = 0, [], ""
    for char in text:
        depth += (char in "([{<") - (char in ")]}>")
        if char == "," and not depth:
            parts.append(part.strip())
            part = ""
        else:
            part += char
    return parts + [part.strip()] if part.strip() else parts


def get_list(line, start):
    depth = 0
    for i in range(start, len(line)):
        depth += (line[i] == "(") - (line[i] == ")")
        if not depth:
            return split(line[start + 1:i])
    return []


def get_stack(types):
    """Sizes of the arguments that do not fit into registers."""
    real = [t for t in types if t in ("float", "double")]
    whole = [t for t in types if t not in ("float", "double")]
    return [SIZES.get(t, 8) for t in whole[REGISTERS:] + real[REGISTERS:]]


def scan(entry):
    with tempfile.NamedTemporaryFile(suffix=".ll") as out:
        command = re.sub(r" -M[DP]\b| -M[TF] \S+", "", entry["command"])
        command = re.sub(r" -o \S+", f" -o {out.name}", command).replace(" -c ", " -O0 -S -emit-llvm ")
        run = subprocess.run(command, shell=True, cwd=entry["directory"], capture_output=True, text=True)
        text = open(out.name, errors="replace").read()
    file = os.path.basename(entry["file"])
    functions, calls = {}, set()
    for line in text.splitlines():
        if line.startswith("define"):
            match = re.search(r'@("[^"]*"|[\w.$]+)\(', line)
            types = [a.split()[0] for a in get_list(line, match.end() - 1)]
            functions[(file if " internal " in line else "", match[1])] = tuple(types)
            continue
        match = re.search(r'\bcall\b(.*?)(?:@("[^"]*"|[\w.$]+)|%[\w.]+)\(', line)
        if match and "@llvm." not in line:
            types = [a.split()[0] for a in get_list(line, match.end() - 1)]
            calls.add((file, match[2], tuple(types), "...)" in match[1]))
    return file, functions, calls, run.returncode


def main():
    build = os.path.abspath(sys.argv[1])
    entries = json.loads(subprocess.run(["ninja", "-C", build, "-t", "compdb"], capture_output=True, text=True, check=True).stdout)
    entries = [e for e in entries if re.search(r"\.(c|cpp)$", e["file"]) and " -c " in e["command"] and "platform_test" not in e["output"]]
    functions, calls, problems = {}, set(), []
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        for file, found, used, failed in pool.map(scan, entries):
            functions.update(found)
            calls |= used
            if failed:
                problems.append(f"{file}: does not compile, is this a build with Clang?")
    for file, name, types, is_open in sorted(calls, key=str):
        own = functions.get((file, name)) or functions.get(("", name))
        if name in PRINTERS and not is_open:
            problems.append(f"{file}: {name} is declared without ...")
        if not own:
            continue
        if ("..." in own) != is_open:
            problems.append(f"{file}: only one of {name} and its declaration has ...")
        elif not is_open and get_stack(own) != get_stack(types):
            problems.append(f"{file}: {name} takes stack arguments of {get_stack(own)} bytes and gets {get_stack(types)}")
    print("\n".join(problems))
    print(f"{len(entries)} files, {len(calls)} kinds of calls checked, {len(problems)} problems")
    sys.exit(bool(problems))


if __name__ == "__main__":
    main()
