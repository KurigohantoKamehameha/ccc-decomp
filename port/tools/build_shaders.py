#!/usr/bin/env python3
"""Turns port/shaders/game.hlsl into port/shaders/game_shaders.h: for Vulkan, for Direct3D 12 and as text for OpenGL.

Only needed after a change of the shader. Takes the folder of Microsoft's DirectXShaderCompiler (with bin/ and lib/) and the
spirv-cross program.
"""
import argparse
import os
import pathlib
import re
import subprocess
import tempfile

SHADERS = pathlib.Path(__file__).resolve().parent.parent / "shaders"
STAGES = [("Vertex", "vs_6_0"), ("Pixel", "ps_6_0")]
FORMATS = [("Spirv", ["-spirv"]), ("Dxil", [])]
# OpenGL's depth goes from -1 to 1, and its pictures start at the bottom.
GLSL_OPTIONS = {"Vertex": ["--fixup-clipspace", "--flip-vert-y"], "Pixel": []}
# The two stages have to call what passes between them by the same name.
GLSL_NAMES = {"Vertex": "out_var_", "Pixel": "in_var_"}


def make_glsl(converter, spirv, stage):
    text = subprocess.run([converter, spirv, "--version", "120", "--no-es", "--no-420pack-extension", "--relax-nan-checks", "--flatten-ubo",
                           *GLSL_OPTIONS[stage]], check=True, capture_output=True, text=True).stdout
    # The first line is written by the program, because phones need another one.
    text = text.split("\n", 1)[1].replace(GLSL_NAMES[stage], "middle_")
    text = re.sub(r"SPIRV_Cross_Combined\w+", "u_Texture", text).replace("type_Place", "u_Place").replace("type_Shade", "u_Shade")
    return re.sub(r"\n\s*\n+", "\n", text).strip().split("\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("dxc", type=pathlib.Path, help="folder of the DirectXShaderCompiler")
    parser.add_argument("spirv_cross", type=pathlib.Path, help="the spirv-cross program")
    arguments = parser.parse_args()
    dxc = arguments.dxc.expanduser()
    binary = ["// Made by tools/build_shaders.py from game.hlsl. Do not edit."]
    texts = list(binary)
    for stage, profile in STAGES:
        for name, options in FORMATS:
            with tempfile.TemporaryDirectory() as folder:
                out = pathlib.Path(folder) / "shader"
                subprocess.run([dxc / "bin/dxc", "-T", profile, "-E", "Main" + stage, "-O3", *options, "-Fo", out, SHADERS / "game.hlsl"],
                               check=True, env={**os.environ, "LD_LIBRARY_PATH": str(dxc / "lib")}, stdout=subprocess.DEVNULL)
                data = out.read_bytes()
                if name == "Spirv":
                    glsl = make_glsl(arguments.spirv_cross.expanduser(), out, stage)
            binary.append(f"static const unsigned char s_{stage}{name}[] = {{")
            for i in range(0, len(data), 24):
                binary.append("    " + ", ".join(str(byte) for byte in data[i:i + 24]) + ",")
            binary.append("};")
        texts.append(f"static const char s_{stage}Glsl[] =")
        texts += [f'    "{line}\\n"' for line in glsl]
        texts[-1] += ";"
    (SHADERS / "game_shaders.h").write_text("\n".join(binary) + "\n")
    (SHADERS / "game_shaders_glsl.h").write_text("\n".join(texts) + "\n")


if __name__ == "__main__":
    main()
