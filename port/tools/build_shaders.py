#!/usr/bin/env python3
"""Turns the shaders in port/shaders into headers: for Vulkan, for Direct3D 12, and as text for Metal and OpenGL.

Only needed after a change of a shader. Takes the folder of Microsoft's DirectXShaderCompiler (with bin/ and lib/) and the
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
# OpenGL 2.1 cannot count vertices, so there the port brings its own vertex shader for the movies.
FILES = [("game", "", ["Vertex", "Pixel"]), ("movie", "Movie", ["Pixel"])]


def make_glsl(converter, spirv, stage):
    text = subprocess.run([converter, spirv, "--version", "120", "--no-es", "--no-420pack-extension", "--relax-nan-checks", "--flatten-ubo",
                           *GLSL_OPTIONS[stage]], check=True, capture_output=True, text=True).stdout
    # The first line is written by the program, because phones need another one.
    text = text.split("\n", 1)[1].replace(GLSL_NAMES[stage], "middle_")
    if "g_Picture" in text:
        text = re.sub(r"SPIRV_Cross_Combinedg_Values\w+", "u_Values", re.sub(r"SPIRV_Cross_Combinedg_Picture\w+", "u_Picture", text))
    text = re.sub(r"SPIRV_Cross_Combined\w+", "u_Texture", text)
    text = re.sub(r"type_(Place|Shade|Layer)", r"u_\1", text)
    return re.sub(r"\n\s*\n+", "\n", text).strip().split("\n")


def make_msl(converter, spirv):
    """SDL gives the uniform buffer and the textures of each stage the numbers that they have in the HLSL code."""
    text = subprocess.run([converter, spirv, "--msl", "--msl-version", "20100", "--msl-decoration-binding"], check=True, capture_output=True,
                          text=True).stdout
    return re.sub(r"\n\s*\n+", "\n", text).strip().split("\n")


def add_text(lines, name, text):
    lines.append(f"static const char {name}[] =")
    lines += ['    "' + line.replace("\\", "\\\\").replace('"', '\\"') + '\\n"' for line in text]
    lines[-1] += ";"


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("dxc", type=pathlib.Path, help="folder of the DirectXShaderCompiler")
    parser.add_argument("spirv_cross", type=pathlib.Path, help="the spirv-cross program")
    arguments = parser.parse_args()
    dxc = arguments.dxc.expanduser()
    for file, prefix, texts_of in FILES:
        convert(dxc, arguments.spirv_cross.expanduser(), file, prefix, texts_of)


def convert(dxc, converter, file, prefix, texts_of):
    binary = [f"// Made by tools/build_shaders.py from {file}.hlsl. Do not edit."]
    texts = list(binary)
    metal = list(binary)
    for stage, profile in STAGES:
        for name, options in FORMATS:
            with tempfile.TemporaryDirectory() as folder:
                out = pathlib.Path(folder) / "shader"
                subprocess.run([dxc / "bin/dxc", "-T", profile, "-E", "Main" + stage, "-O3", *options, "-Fo", out, SHADERS / f"{file}.hlsl"],
                               check=True, env={**os.environ, "LD_LIBRARY_PATH": str(dxc / "lib")}, stdout=subprocess.DEVNULL)
                data = out.read_bytes()
                if name == "Spirv":
                    msl = make_msl(converter, out)
                if name == "Spirv" and stage in texts_of:
                    glsl = make_glsl(converter, out, stage)
            binary.append(f"static const unsigned char s_{prefix}{stage}{name}[] = {{")
            for i in range(0, len(data), 24):
                binary.append("    " + ", ".join(str(byte) for byte in data[i:i + 24]) + ",")
            binary.append("};")
        if stage in texts_of:
            add_text(texts, f"s_{prefix}{stage}Glsl", glsl)
        add_text(metal, f"s_{prefix}{stage}Msl", msl)
    (SHADERS / f"{file}_shaders.h").write_text("\n".join(binary) + "\n")
    (SHADERS / f"{file}_shaders_msl.h").write_text("\n".join(metal) + "\n")
    (SHADERS / f"{file}_shaders_glsl.h").write_text("\n".join(texts) + "\n")


if __name__ == "__main__":
    main()
