"""The texts that come with the program: a short guide and all licences.

    player_files.py OUTPUT --libraries FOLDER...

writes player_files.h, with which the Windows program carries them inside. package.py puts the same ones beside the Linux program.
Every folder of a library has its licence in licenses/.
"""

import argparse
import pathlib
import re
import sys
import zlib

PORT = pathlib.Path(__file__).resolve().parents[1]
GUIDE = "READ ME.txt"
TEXT = """Fate/Extra CCC for {system}, version {version}

You need your own disc image (.iso) of the Japanese game, or of the game with the English or the Chinese translation.

{start}

The Japanese disc needs nothing else. For English, choose the ZIP file of the English patch (version 1.0) too, as its team hands it out. It only
fits the disc version, not the one of the PlayStation Store. For Chinese, add the disc image of the Chinese version. "PC SETTINGS" in the options
of the game changes the language. A file you get later can be dropped on the program at any time.

{update} Your saves and settings are in the folder "save".
{extra}
This is a fan project without any connection to the makers of the game. It contains no data of the game.
Source code and help: https://github.com/KurigohantoKamehameha/ccc-decomp
The program is free software under the GNU General Public License 3.0 (LICENSE.txt). The licences of the libraries in it are in "licenses".
"""
WINDOWS = {
    "start": "Start the program. It asks for everything once and copies what it needs, about 1 GB.",
    "update": "To update, replace the program with the new one.",
}
LINUX = {
    "start": "1. Unpack this folder to a place where you may write.\n"
             "2. Start ccc. It asks for everything once and copies what it needs, about 1 GB.",
    "update": "To update, replace the files of this folder with the new ones.",
}
LINUX_32 = """
This is the 32-bit version. It needs the 32-bit libraries of your system for graphics, which are there when Steam is installed.
"""


def get_version():
    return re.search(r'"([0-9.]+)"', (PORT / "version.h").read_text()).group(1)


def get_files(is_windows, is_64, libraries):
    """Names and contents, in a fixed order."""
    system = f"{'64' if is_64 else '32'}-bit {'Windows' if is_windows else 'Linux'}"
    guide = TEXT.format(system=system, version=get_version(), extra="" if is_windows or is_64 else LINUX_32, **(WINDOWS if is_windows else LINUX))
    files = {GUIDE: guide, "LICENSE.txt": (PORT.parent / "LICENSE").read_text(encoding="utf-8")}
    for folder in [PORT, *libraries]:
        found = sorted((folder / "licenses").glob("*"))
        if not found:
            sys.exit(f"{folder} has no licenses")
        for path in found:
            files[f"licenses/{path.name}"] = path.read_text(encoding="utf-8")
    end = "\r\n" if is_windows else "\n"
    return {name: "\n".join(text.splitlines()).replace("\n", end).encode() + end.encode() for name, text in files.items()}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=pathlib.Path)
    parser.add_argument("--is-64", type=int, required=True)
    parser.add_argument("--libraries", type=pathlib.Path, nargs="+", required=True)
    args = parser.parse_args()
    lines = ["// Made by tools/player_files.py", "#include <stdint.h>", ""]
    rows = []
    for index, (name, data) in enumerate(get_files(True, args.is_64, args.libraries).items()):
        packer = zlib.compressobj(9, zlib.DEFLATED, -15)
        packed = packer.compress(data) + packer.flush()
        lines.append(f"static const uint8_t s_File{index}[] = {{{','.join(map(str, packed))}}};")
        rows.append(f'    {{"{name}", s_File{index}, {len(packed)}, {len(data)}}},')
    lines += ["static const PlayerFile s_PlayerFiles[] = {", *rows, "};", ""]
    text = "\n".join(lines)
    path = args.output / "player_files.h"
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


if __name__ == "__main__":
    main()
