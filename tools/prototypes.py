"""Prototypes of the functions declared or defined in src/ (read_protos).

Copied from prototypes.py of https://github.com/YggdrasziI/psp-decomp-tools (CC0-1.0),
commit 29a56ea; only read_protos and its helpers are kept, and NAME also takes
this project's named functions (Prefix_Name).
"""

import argparse
import collections
import re
import sys
from pathlib import Path
from types import SimpleNamespace


NAME = r"(func_[0-9A-F]{8}(?:_\w+)?|sce\w+|[A-Z][A-Za-z0-9]*_\w+)"
# `extern T f(args);`, `extern "C" T f(args) {` or `T f(args) {`, one per line
PROTO = re.compile(r"^(?:extern\s+(?:\"C\"\s+)?)?((?:const\s+|unsigned\s+|signed\s+)?\w+[\s\*]*?)\s*\b" + NAME
                   + r"\(([^()]*)\)\s*([;{])", re.M)
FLOAT = re.compile(r"^(?:const\s+)?(float|f32)\b(?![\s\w]*\*)")
# The Allegrex FPU is single precision: a double goes in a pair of integer registers
DOUBLE = re.compile(r"^(?:const\s+)?(double|f64)\b(?![\s\w]*\*)")


# `typedef T Name;` (no braces nor parentheses), one per statement
TYPEDEF_SIMPLE = re.compile(r"\btypedef\s+([^{}();]*?)\s*\b(\w+)\s*;")
# Classes of the base types: how a value of that type is passed and extended
BASE_CLASS = {
    "void": "void",
    "char": "char",  # signedness depends on the compiler: compared by size only
    "s8": "s8", "signed char": "s8",
    "u8": "u8", "unsigned char": "u8",
    "s16": "s16", "short": "s16", "signed short": "s16", "short int": "s16",
    "u16": "u16", "unsigned short": "u16", "unsigned short int": "u16",
    "s32": "w32", "int": "w32", "signed": "w32", "signed int": "w32", "long": "w32",
    "long int": "w32", "u32": "w32", "unsigned": "w32", "unsigned int": "w32",
    "unsigned long": "w32", "size_t": "w32",
    "s64": "w64", "u64": "w64", "long long": "w64", "unsigned long long": "w64",
    "f32": "f32", "float": "f32", "f64": "f64", "double": "f64",
}
SIZE = {"char": 8, "s8": 8, "u8": 8, "s16": 16, "u16": 16}


def type_class(t: str, typedefs: dict[str, str], aggregates: set[str], depth: int = 0) -> str | None:
    """Class of a C type (BASE_CLASS values, "agg" for a struct by value), None if not known."""
    t = re.sub(r"\b(const|volatile|register|static|extern|inline)\b", " ", t)
    if "*" in t or "[" in t:
        return "w32"
    t = " ".join(t.split())
    if t in BASE_CLASS:
        return BASE_CLASS[t]
    if t.startswith("enum "):
        return "w32"
    if t.startswith(("struct ", "union ")) or t in aggregates:
        return "agg"
    if t in typedefs and depth < 8:
        return type_class(typedefs[t], typedefs, aggregates, depth + 1)
    return None


def same_class(a: str | None, b: str | None) -> bool:
    if a is None or b is None or a == b:
        return True
    # plain char against s8 or u8: the signedness of char is not known here
    return "char" in (a, b) and SIZE.get(a) == SIZE.get(b) == 8


def param_type(param: str) -> str:
    """Type of a parameter: `char *p` -> `char *`, `s32` -> `s32`."""
    p = param.replace("*", " * ").split()
    if len(p) > 1 and re.fullmatch(r"\w+", p[-1]) and p[-1] not in BASE_CLASS \
            and " ".join(p[:-1]) not in ("unsigned", "signed", "long", "short", "struct", "union", "enum",
                                         "const struct", "const union", "const enum") \
            and p[-1] not in ("int", "char", "long", "short"):
        p = p[:-1]
    return " ".join(p)


def read_typedefs(text: str) -> dict[str, str]:
    return {m.group(2): m.group(1) for m in TYPEDEF_SIMPLE.finditer(text)}


TYPEDEF_AGGREGATE = re.compile(r"\btypedef\s+(?:struct|union)\b[^{;]*\{")


def aggregate_names(text: str) -> set[str]:
    """Names of the `typedef struct { ... } Name;` (and union) types of a source."""
    names = set()
    for m in TYPEDEF_AGGREGATE.finditer(text):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        name = re.match(r"\s*(\w+)\s*;", text[i:])
        if name:
            names.add(name.group(1))
    return names


class Proto:
    def __init__(self, ret: str, params: str, path: Path, line: int, definition: bool,
                 aggregates: set[str] = frozenset(), typedefs: dict[str, str] | None = None):
        self.ret = " ".join(ret.split()).replace(" *", "*")
        p = params.strip()
        self.known = p != ""  # `f()` in C: no prototype
        self.params = [] if p in ("", "void") else [x.strip() for x in p.split(",")]
        self.path, self.line, self.definition = path, line, definition
        # a struct returned by value: its address comes first, in $a0
        self.hidden = "*" not in self.ret and (self.ret in aggregates
                                               or re.match(r"(struct|union)\b", self.ret) is not None)
        typedefs = typedefs or {}
        self.ret_class = type_class(self.ret, typedefs, aggregates)
        self.param_classes = [type_class(param_type(x), typedefs, aggregates) if x != "..." else "..."
                              for x in self.params]
        self.int_classes = [c for c in self.param_classes if c not in ("f32", "...")]
        self.float_classes = [c for c in self.param_classes if c == "f32"]

    @property
    def count(self) -> int:
        return len(self.params)

    @property
    def int_count(self) -> int:
        """Integer registers taken by the arguments, with the hidden result address
        of a struct returned by value first. Floats go to $f12 and up; a 64-bit
        value (long long, double) takes an aligned pair: $a2-$a3 after one 32-bit
        argument, $a1 left unused."""
        n = int(self.hidden)
        for x, c in zip(self.params, self.param_classes):
            if FLOAT.match(x) or x == "...":
                continue
            if DOUBLE.match(x) or c in ("w64", "f64"):
                n += n % 2 + 2
            else:
                n += 1
        return n

    def where(self) -> str:
        return f"{self.path.relative_to(project.ROOT).as_posix()}:{self.line}"

    def text(self, name: str) -> str:
        return f"{self.ret} {name}({', '.join(self.params) or 'void'})"


def read_protos(src_dir: Path, include_dir: Path | None = None) -> dict[str, list[Proto]]:
    protos = collections.defaultdict(list)
    common_typedefs, common_aggregates = {}, set()
    for path in sorted(include_dir.rglob("*.h")) if include_dir and include_dir.exists() else []:
        text = path.read_text(encoding="utf-8", errors="replace")
        common_typedefs.update(read_typedefs(text))
        common_aggregates |= aggregate_names(text)
    for path in sorted(src_dir.rglob("*.c*")):
        text = path.read_text(encoding="utf-8")
        aggregates = common_aggregates | aggregate_names(text)
        typedefs = common_typedefs | read_typedefs(text)
        for m in PROTO.finditer(text):
            if m.group(1).strip() in ("return", "else"):
                continue
            line = text.count("\n", 0, m.start()) + 1
            protos[m.group(2)].append(Proto(m.group(1), m.group(3), path, line, m.group(4) == "{",
                                            aggregates, typedefs))
    return protos
