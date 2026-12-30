#!/usr/bin/env python3
"""Turns port/shaders/game.hlsl into port/shaders/game_shaders.h, for Vulkan and for Direct3D 12.

Only needed after a change of the shader. Takes the folder of Microsoft's DirectXShaderCompiler (with bin/ and lib/).
"""
import argparse
import os
import pathlib
import subprocess
import tempfile

SHADERS = pathlib.Path(__file__).resolve().parent.parent / "shaders"
STAGES = [("Vertex", "vs_6_0"), ("Pixel", "ps_6_0")]
FORMATS = [("Spirv", ["-spirv"]), ("Dxil", [])]


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("dxc", type=pathlib.Path, help="folder of the DirectXShaderCompiler")
    dxc = parser.parse_args().dxc.expanduser()
    lines = ["// Made by tools/build_shaders.py from game.hlsl. Do not edit."]
    for stage, profile in STAGES:
        for name, options in FORMATS:
            with tempfile.TemporaryDirectory() as folder:
                out = pathlib.Path(folder) / "shader"
                subprocess.run([dxc / "bin/dxc", "-T", profile, "-E", "Main" + stage, "-O3", *options, "-Fo", out, SHADERS / "game.hlsl"],
                               check=True, env={**os.environ, "LD_LIBRARY_PATH": str(dxc / "lib")}, stdout=subprocess.DEVNULL)
                data = out.read_bytes()
            lines.append(f"static const unsigned char s_{stage}{name}[] = {{")
            for i in range(0, len(data), 24):
                lines.append("    " + ", ".join(str(byte) for byte in data[i:i + 24]) + ",")
            lines.append("};")
    (SHADERS / "game_shaders.h").write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
