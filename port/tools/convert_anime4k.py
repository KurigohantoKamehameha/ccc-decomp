#!/usr/bin/env python3
"""Turns two of Anime4K's networks into port/shaders/movie_weights.h, for movie.hlsl.

usage: convert_anime4k.py Anime4K_Restore_CNN_S.glsl Anime4K_Upscale_CNN_x2_S.glsl

Both come from https://github.com/bloc97/Anime4K (MIT licence, commit 7684e95). Only needed to take other networks: every
layer but the last has to read nothing but the one before it, in a square of 3 by 3 points.
"""
import pathlib
import re
import sys

OUT = pathlib.Path(__file__).resolve().parent.parent / "shaders/movie_weights.h"


def read_layers(text):
    for part in text.split("//!DESC ")[1:]:
        if "Depth-to-Space" in part:
            continue
        # Whether a part of the layer reads the values as they are, only those above 0 or only those below
        signs = {name: 0 if "max" not in body else -1 if "max(-" in body else 1
                 for name, body in re.findall(r"#define (go_\d+)\([^)]*\) \((.*)\)", part)}
        bias = [float(x) for x in re.search(r"result \+= vec4\(([^)]*)\)", part).group(1).split(",")]
        places = [[0.0] * 32 for _ in range(9)]
        for matrix, name, x, y in re.findall(r"mat4\(([^)]*)\) \* (go_\d+)\(([-\d.]+), ([-\d.]+)\)", part):
            values = [float(value) for value in matrix.split(",")]
            place = places[(int(float(y)) + 1) * 3 + int(float(x)) + 1]
            if signs[name] >= 0:
                place[:16] = values
            if signs[name] <= 0:
                place[16:] = values if signs[name] else [-value for value in values]
        yield bias + [value for place in places for value in place]


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    texts = [pathlib.Path(path).read_text() for path in sys.argv[1:]]
    licence = re.match(r"(//(?!!).*\n|\n)+", texts[0]).group(0).strip()
    layers = [list(read_layers(text)) for text in texts]
    lines = ["// Made by tools/convert_anime4k.py from the networks Restore CNN S and Upscale CNN x2 S of Anime4K. Do not edit.", "//",
             *licence.replace("\n\n", "\n//\n").split("\n"), "#define MOVIE_LAYERS %d" % sum(map(len, layers)),
             "// The layers up to here clean the picture, the others enlarge it.", "#define MOVIE_CLEANING_LAYERS %d" % len(layers[0]),
             "#define MOVIE_WEIGHTS %d" % len(layers[0][0]), "", "static const float s_MovieWeights[MOVIE_LAYERS][MOVIE_WEIGHTS] = {"]
    for layer in layers[0] + layers[1]:
        lines.append("    {")
        for i in range(0, len(layer), 10):
            lines.append("        " + ", ".join("%.6gf" % value if value % 1 else "%.1ff" % value for value in layer[i:i + 10]) + ",")
        lines.append("    },")
    OUT.write_text("\n".join(lines) + "\n};\n")


if __name__ == "__main__":
    main()
