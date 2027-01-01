"""Packs a finished program for players, without its debug information.

    package.py BUILD OUTPUT --libraries FOLDER...

BUILD is the folder of a finished build for Windows or Linux with a window. OUTPUT is the name of the package without its ending. For Windows it is
the program alone, which has the guide, the licences and SDL inside. For Linux it is a .tar.gz, which keeps the right to start the program, with
the texts beside it. Every folder of a library has its licence in licenses/. Nothing of the game is in the package.
"""

import argparse
import pathlib
import shutil
import struct
import subprocess
import sys
import tarfile
import tempfile

import player_files

FOLDER = "fate-extra-ccc"
# Larger than the program ever gets. The game's data would be.
MOST_BYTES = 40_000_000
# They come with Windows.
SYSTEM = {"advapi32", "bcrypt", "gdi32", "imm32", "kernel32", "msvcrt", "ole32", "oleaut32", "setupapi", "shell32", "user32", "version", "winhttp",
          "winmm"}


def has_64_bits(program):
    data = program.read_bytes()
    if data[:4] == b"\x7fELF":
        return data[4] == 2
    return struct.unpack_from("<H", data, struct.unpack_from("<I", data, 0x3C)[0] + 4)[0] == 0x8664


def get_libraries(data):
    """The names of the DLLs that a Windows program needs."""
    head = struct.unpack_from("<I", data, 0x3C)[0]
    count, optional_size = struct.unpack_from("<H", data, head + 6)[0], struct.unpack_from("<H", data, head + 20)[0]
    optional = head + 24
    directory = optional + (112 if struct.unpack_from("<H", data, optional)[0] == 0x20B else 96)
    sections = [struct.unpack_from("<4I", data, optional + optional_size + i * 40 + 8) for i in range(count)]

    def find(address):
        for size, start, raw_size, raw in sections:
            if start <= address < start + max(size, raw_size):
                return address - start + raw
        sys.exit("the program is damaged")

    at = find(struct.unpack_from("<I", data, directory + 8)[0])
    names = []
    while name := struct.unpack_from("<I", data, at + 12)[0]:
        begin = find(name)
        names.append(data[begin:data.index(b"\0", begin)].decode().lower().removesuffix(".dll"))
        at += 20
    return names


def check_windows(program, libraries):
    data = program.read_bytes()
    others = sorted(name for name in get_libraries(data) if name not in SYSTEM and not name.startswith("api-ms-win-"))
    if others:
        sys.exit(f"the program needs {', '.join(others)}, so it does not work as a single file")
    for name in player_files.get_files(True, has_64_bits(program), libraries):
        if name.encode() not in data:
            sys.exit(f"{name} is not in the program")


def pack_linux(program, output, libraries):
    package = output.with_name(output.name + ".tar.gz")
    with tempfile.TemporaryDirectory() as temporary:
        folder = pathlib.Path(temporary) / FOLDER
        folder.mkdir()
        shutil.copy(program, folder / "ccc")
        for name, data in player_files.get_files(False, has_64_bits(program), libraries).items():
            (folder / name).parent.mkdir(exist_ok=True)
            (folder / name).write_bytes(data)
        with tarfile.open(package, "w:gz") as archive:
            archive.add(folder, FOLDER)
    return package


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("build", type=pathlib.Path)
    parser.add_argument("output", type=pathlib.Path)
    parser.add_argument("--libraries", type=pathlib.Path, nargs="+", required=True)
    parser.add_argument("--strip", default="strip")
    args = parser.parse_args()
    is_windows = (args.build / "ccc.exe").exists()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as temporary:
        program = pathlib.Path(temporary) / ("ccc.exe" if is_windows else "ccc")
        subprocess.run([args.strip, "-o", str(program), str(args.build / program.name)], check=True)
        if program.stat().st_size > MOST_BYTES:
            sys.exit(f"{program.stat().st_size} bytes are too many for a program without data")
        if is_windows:
            check_windows(program, args.libraries)
            package = args.output.with_name(args.output.name + ".exe")
            shutil.copy(program, package)
        else:
            package = pack_linux(program, args.output, args.libraries)
    print(f"{package}: {package.stat().st_size} bytes")


if __name__ == "__main__":
    main()
