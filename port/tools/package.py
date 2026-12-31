"""Packs a finished program for players: the program without its debug information, the libraries it needs, a short text and all licences.

    package.py BUILD OUTPUT --libraries FOLDER...

BUILD is the folder of a finished build for Windows or Linux with a window. OUTPUT is the name of the package without its ending: a .zip for
Windows, a .tar.gz for Linux, which keeps the right to start the program. Every folder of a library has its licence in licenses/.
Nothing of the game is in the package, and the script refuses to pack anything it does not know.
"""

import argparse
import pathlib
import shutil
import struct
import subprocess
import sys
import tarfile
import tempfile
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[2]
FOLDER = "fate-extra-ccc"
# Larger than the program ever gets. The game's data would be.
MOST_BYTES = 40_000_000
TEXT = """Fate/Extra CCC for {system}, version {version}

You need your own disc image (.iso) of the Japanese game or of the game with the English patch (version 1.0).

1. Unpack this folder to a place where you may write.
2. Start {program}. It asks for everything once and copies what it needs, about 1 GB.

The Japanese disc needs nothing else. For English, choose the ZIP file of the English patch too, as its team hands it out. It only fits the disc
version, not the one of the PlayStation Store. "PC SETTINGS" in the options of the game changes the language. A file you get later can be
dropped on the program at any time.

To update, replace the files of this folder with the new ones. Your saves and settings are in the folder "save".
{extra}
This is a fan project without any connection to the makers of the game. It contains no data of the game.
Source code and help: https://github.com/KurigohantoKamehameha/ccc-decomp
The program is free software under the GNU General Public License 3.0 (LICENSE.txt). The licences of the libraries in it are in "licenses".
"""
LINUX_32 = """
This is the 32-bit version. It needs the 32-bit libraries of your system for graphics, which are there when Steam is installed.
"""


def get_version():
    return subprocess.run(["git", "-C", str(ROOT), "describe", "--always", "--tags", "--match", "port-*"], capture_output=True, text=True,
                          check=True).stdout.strip()


def has_64_bits(program):
    data = program.read_bytes()
    if data[:4] == b"\x7fELF":
        return data[4] == 2
    return struct.unpack_from("<H", data, struct.unpack_from("<I", data, 0x3C)[0] + 4)[0] == 0x8664


def copy_licenses(folders, target):
    target.mkdir()
    for folder in [ROOT / "port", *folders]:
        found = sorted((folder / "licenses").glob("*"))
        if not found:
            sys.exit(f"{folder} has no licenses")
        for path in found:
            shutil.copy(path, target / path.name)


def write_text(path, text, is_windows):
    path.write_bytes(text.replace("\n", "\r\n" if is_windows else "\n").encode())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("build", type=pathlib.Path)
    parser.add_argument("output", type=pathlib.Path)
    parser.add_argument("--libraries", type=pathlib.Path, nargs="+", required=True)
    parser.add_argument("--strip", default="strip")
    args = parser.parse_args()
    is_windows = (args.build / "ccc.exe").exists()
    program = "ccc.exe" if is_windows else "ccc"
    with tempfile.TemporaryDirectory() as temporary:
        folder = pathlib.Path(temporary) / FOLDER
        folder.mkdir()
        subprocess.run([args.strip, "-o", str(folder / program), str(args.build / program)], check=True)
        if is_windows:
            shutil.copy(args.build / "SDL3.dll", folder)
        is_64 = has_64_bits(args.build / program)
        system = f"{'64' if is_64 else '32'}-bit {'Windows' if is_windows else 'Linux'}"
        text = TEXT.format(system=system, version=get_version(), program=program, extra="" if is_windows or is_64 else LINUX_32)
        write_text(folder / "READ ME.txt", text, is_windows)
        write_text(folder / "LICENSE.txt", (ROOT / "LICENSE").read_text(encoding="utf-8"), is_windows)
        copy_licenses(args.libraries, folder / "licenses")
        files = sorted(path for path in folder.rglob("*") if path.is_file())
        size = sum(path.stat().st_size for path in files)
        if size > MOST_BYTES:
            sys.exit(f"{size} bytes are too many for a program without data")
        args.output.parent.mkdir(parents=True, exist_ok=True)
        if is_windows:
            package = args.output.with_name(args.output.name + ".zip")
            with zipfile.ZipFile(package, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
                for path in files:
                    archive.write(path, path.relative_to(temporary))
        else:
            package = args.output.with_name(args.output.name + ".tar.gz")
            with tarfile.open(package, "w:gz") as archive:
                archive.add(folder, FOLDER)
    print(f"{package}: {package.stat().st_size} bytes")
    for path in files:
        print("  ", path.relative_to(temporary))


if __name__ == "__main__":
    main()
