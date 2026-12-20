#!/usr/bin/env python3
"""Write sources for unmatched functions that are clones of matched ones.

A function is a clone when its instructions are those of a matched function apart
from the symbols it uses (func_/D_/jtbl_ names) and its branch labels; with
--constants, also when some immediates differ one to one and each appears as a
literal in the template source. The template source is copied with the symbols
(and the function's own name) renamed, and written as a bt.py file, so every
candidate is compiled and compared before it is kept.

Matching core (shape, one_to_one, constants, put_constants) copied from
clone_units.py of https://github.com/YggdrasziI/psp-decomp-tools (CC0-1.0),
commit 29a56ea; input and output rewritten for this repository.

Usage:
  python3 tools/clone_units.py [--constants] [--out FILE]
  BT_ID=<n> BT_ACC=<dir> python3 tools/bt.py FILE
"""

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*?)\s*$")
GLABEL = re.compile(r"^\s*glabel (\S+)")
END = re.compile(r"^\s*(?:endlabel|nonmatching|\.section|glabel)\b")
LABEL = re.compile(r"\.L([0-9A-F]{8})(?:_\w+)?")
SYMBOL = re.compile(r"\b(?:func|D|jtbl)_[0-9A-F]{8}(?:_\w+)?\b")
FUNC_ADDR = re.compile(r"^func_([0-9A-F]{8})")
ASM_NUM = re.compile(r"(?<![\w.$])-?(?:0x[0-9A-Fa-f]+|\d+)\b")
C_NUM = re.compile(r"(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+)(?![\w.])")

def functions_of(path: Path) -> dict[str, list[tuple[int, str, str]]]:
    """name -> [(vram, mnemonic, operands)] for every glabel of an asm file."""
    out: dict[str, list] = {}
    cur = None
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if m := GLABEL.match(line):
            cur = out.setdefault(m.group(1), [])
            continue
        if cur is None:
            continue
        if m := INSN.match(line):
            cur.append((int(m.group(1), 16), m.group(2), m.group(3)))
        elif END.match(line):
            cur = None
    return out


def shape(insns: list):
    """(exact key, loose key, symbols per instruction, immediates per instruction).

    Both keys mask the symbols and make the labels relative; the loose key also
    masks the immediates."""
    while insns and insns[-1][1] == "nop":
        insns = insns[:-1]
    if not insns:
        return (), (), [], []
    start = insns[0][0]
    exact, loose, syms, nums = [], [], [], []
    for vram, mnem, ops in insns:
        ops = LABEL.sub(lambda m: "L_%d" % ((int(m.group(1), 16) - start) // 4), ops)
        syms.append(SYMBOL.findall(ops))
        ops = SYMBOL.sub("S", ops)
        exact.append(mnem + " " + ops)
        nums.append([int(n, 0) for n in ASM_NUM.findall(ops)])
        loose.append(mnem + " " + ASM_NUM.sub("#", ops))
    return tuple(exact), tuple(loose), syms, nums


def one_to_one(pairs) -> dict | None:
    """a -> b for the given pairs, or None if some a or b has two partners."""
    fwd, back = {}, {}
    for a, b in pairs:
        if fwd.setdefault(a, b) != b or back.setdefault(b, a) != a:
            return None
    return fwd


def constants(tnums: list, cnums: list, source: str) -> dict[int, int] | None:
    """Template value -> clone value for the immediates that differ, or None when
    the values do not map one to one or a differing value is not a literal of
    the source (with the same sign on both sides)."""
    m = one_to_one((t, c) for ts, cs in zip(tnums, cnums) for t, c in zip(ts, cs))
    if m is None:
        return None
    diff = {t: c for t, c in m.items() if t != c}
    lits = {int(x, 0) for x in C_NUM.findall(source)}
    for t, c in diff.items():
        if (t < 0) != (c < 0) or abs(t) not in lits:
            return None
    return diff


def put_constants(text: str, diff: dict[int, int]) -> str:
    absmap = {abs(t): abs(c) for t, c in diff.items()}

    def sub(m):
        tok = m.group(1)
        v = int(tok, 0)
        if v not in absmap:
            return tok
        c = absmap[v]
        if tok[:2] in ("0x", "0X"):
            digits = "%X" % c if any(ch in "ABCDEF" for ch in tok[2:]) or tok[2:].isdigit() else "%x" % c
            return tok[:2] + digits
        return str(c)

    return C_NUM.sub(sub, text)


FLAGS = {"-O2": "", "-O2 CPP": " CPP", "-O2 -Xc=cp": " XC"}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--constants", action="store_true")
    ap.add_argument("--out", default="build/clones.txt")
    args = ap.parse_args()
    funcs = functions_of(ROOT / "asm" / "0.s")
    by_addr = {insns[0][0]: name for name, insns in funcs.items() if insns}
    matched, templates = set(), {}
    for line in (ROOT / "symbols" / "matches.tsv").read_text().splitlines():
        f = line.split("\t")
        if len(f) < 4 or not f[2].startswith("SNC"):
            name = by_addr.get(int(f[1], 16)) if len(f) > 1 else None
            if name:
                matched.add(name)
            continue
        name = by_addr.get(int(f[1], 16))
        if not name:
            continue
        matched.add(name)
        flags = f[3].strip()
        src = ROOT / f[0]
        if flags in FLAGS and src.is_file():
            templates[name] = (src.read_text(), FLAGS[flags])
    exact_idx, loose_idx = {}, {}
    shapes = {}
    for name in templates:
        sh = shape(funcs[name])
        if len(sh[0]) < 4:
            continue
        shapes[name] = sh
        exact_idx.setdefault(sh[0], name)
        loose_idx.setdefault(sh[1], []).append(name)
    out, n_same, n_const = [], 0, 0
    for name, insns in funcs.items():
        if name in matched or not name.startswith("func_"):
            continue
        ex, lo, syms, nums = shape(insns)
        if not ex:
            continue
        kind, tname, diff = None, None, {}
        if ex in exact_idx:
            kind, tname = "same", exact_idx[ex]
        elif args.constants:
            for t in loose_idx.get(lo, []):
                d = constants(shapes[t][3], nums, templates[t][0])
                if d is not None:
                    kind, tname, diff = "const", t, d
                    break
        if not kind:
            continue
        ren = one_to_one((a, b) for sa, sb in zip(shapes[tname][2], syms) for a, b in zip(sa, sb))
        if ren is None:
            continue
        ren = {a: b for a, b in ren.items() if a != b}
        ren[tname] = name
        text, flag = templates[tname]
        if diff:
            text = put_constants(text, diff)
        if ren:
            text = re.sub(r"\b(%s)\b" % "|".join(map(re.escape, sorted(ren, key=len, reverse=True))),
                          lambda m: ren[m.group(1)], text)
        out.append("//== %s%s\n%s\n" % (name, flag, text.rstrip("\n")))
        print("%s %s %s" % (name, kind, tname))
        n_same += kind == "same"
        n_const += kind == "const"
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text("".join(out))
    print("%d same, %d const -> %s" % (n_same, n_const, args.out))


if __name__ == "__main__":
    main()
