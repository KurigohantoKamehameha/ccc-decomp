#!/usr/bin/env python3
import os
import re
import sys

GAME_END = 0x0896E000
GAME2 = (0x0899EFF8, 0x089A67AC)

def is_game(a):
    return a < GAME_END or GAME2[0] <= a < GAME2[1]

txt = open('asm/0.s').read()
funcs = {}
for size, addr in re.findall(r'^nonmatching \w+, (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M):
    funcs[int(addr, 16)] = int(size, 16)
sys.path.insert(0, 'tools')
import matches
done = matches.addresses()
addr_of = {n: int(a, 16) for n, a in re.findall(r'^[gj]label (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M)}
for l in open('symbols/merged_funcs.txt'):
    l = l.split('#')[0].strip()
    if ':' in l:
        k, v = l.split(':', 1)
        if addr_of.get(k.strip()) in done:
            done.update(addr_of[p] for p in v.split())
game = {a: s for a, s in funcs.items() if is_game(a)}
lib = {a: s for a, s in funcs.items() if not is_game(a)}

def line(label, total, d):
    n, b = len(d), sum(total[a] for a in d if a in total)
    nb = sum(total.values())
    pct = 100.0 * b / nb
    bar = '█' * int(pct / 5) + ('▌' if pct % 5 >= 2.5 else '') 
    return '%-9s [%-20s] %6.3f%% of code  (%d / %d functions, %d / %d bytes)' % (
        label, bar, pct, n, len(total), b, nb)

def stats(total, d):
    b = sum(total[a] for a in d if a in total)
    return len(d), len(total), b, sum(total.values())

MODULES = [
    ('Characters, models', 0x08804000), ('Chara table', 0x08820C00), ('Battle rules', 0x088239D0),
    ('Battle', 0x08838D00), ('Battle HUD', 0x08858000), ('Battle units', 0x08861000), ('Menu screens', 0x08871600),
    ('2D layout', 0x088B6300), ('Dungeon UI', 0x088BD700), ('Events', 0x088D5C00), ('Field gimmicks', 0x088DB200),
    ('Engine: graphics, models', 0x088E0000), ('Engine: files, sound, saves', 0x08900000),
    ('Script opcodes', 0x0891A000), ('Script VM, dialog, effects', 0x0893AE00),
    ('Field and dungeons', 0x08959000), ('Game flow', 0x0896A000), ('CRI middleware', GAME_END),
    ('libc, libm, libgcc', 0x0898609C), ('libgu', 0x08996000), ('libsas and other SDK', 0x08999000),
    ('List and task templates', GAME2[0]), ('Other', GAME2[1])]

def module_rows(total):
    rows = {}
    for a, size in total.items():
        name = [n for n, start in MODULES if start <= a][-1]
        r = rows.setdefault(name, [name, 0, 0, 0, 0])
        r[2] += 1
        r[4] += size
        if a in done:
            r[1] += 1
            r[3] += size
    return sorted(rows.values(), key=lambda r: -r[4])

def treemap(rows, x, y, w, h):
    if len(rows) == 1:
        return [(rows[0], x, y, w, h)]
    total = sum(r[4] for r in rows)
    k = min(range(1, len(rows)), key=lambda n: abs(2 * sum(r[4] for r in rows[:n]) - total))
    share = sum(r[4] for r in rows[:k]) / total
    if w >= h:
        return treemap(rows[:k], x, y, w * share, h) + treemap(rows[k:], x + w * share, y, w * (1 - share), h)
    return treemap(rows[:k], x, y, w, h * share) + treemap(rows[k:], x, y + h * share, w, h * (1 - share))

def percent(part, whole):
    return '%.2f' % (int(10000 * part / whole) / 100.0)

def svg(title, total, height):
    n, nt, b, nb = stats(total, done & set(total))
    font = 'font-family="sans-serif" fill="#ffffff"'
    out = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1000 %d" width="1000" height="%d">' % (height + 40, height + 40),
           '<rect width="1000" height="%d" fill="#0d1117"/>' % (height + 40),
           '<text x="8" y="26" font-size="17" %s>%s: %s%% of code (%s / %s functions)</text>' % (
               font, title, percent(b, nb), format(n, ','), format(nt, ','))]
    for i, (r, x, y, w, h) in enumerate(treemap(module_rows(total), 0, 40, 1000, height)):
        x, y, w, h = x + 1, y + 1, w - 2, h - 2
        green = h * r[3] / r[4]
        pct = percent(r[3], r[4])
        out.append('<g><title>%s: %d / %d functions, %s%% of code</title>' % (r[0], r[1], r[2], pct))
        out.append('<clipPath id="c%d"><rect x="%.2f" y="%.2f" width="%.2f" height="%.2f"/></clipPath>' % (i, x, y, w - 4, h))
        out.append('<rect x="%.2f" y="%.2f" width="%.2f" height="%.2f" fill="#6e7681"/>' % (x, y, w, h))
        out.append('<rect x="%.2f" y="%.2f" width="%.2f" height="%.2f" fill="#2ea043"/>' % (x, y, w, green))
        words, lines = r[0].split(), ['']
        for word in words:
            if lines[-1] and (len(lines[-1]) + 1 + len(word)) * 7.6 > w - 12:
                lines.append(word)
            else:
                lines[-1] = (lines[-1] + ' ' + word).strip()
        lines.append('%s%%' % pct.replace('.00', ''))
        for k, text in enumerate(lines):
            if 19 + 16 * k < h:
                out.append('<text x="%.2f" y="%.2f" font-size="13" %s clip-path="url(#c%d)">%s</text>' % (
                    x + 7, y + 19 + 16 * k, font, i, text))
        out.append('</g>')
    return '\n'.join(out + ['</svg>', ''])

def table(title, total):
    n, nt, b, nb = stats(total, done & set(total))
    out = ['## ' + title, '', '| Module | Matched | Functions | Code bytes | % of code |', '|---|--:|--:|--:|--:|']
    for r in module_rows(total):
        out.append('| %s | %s | %s | %s | %s%% |' % (r[0], format(r[1], ','), format(r[2], ','), format(r[4], ','), percent(r[3], r[4])))
    out.append('| **Total** | **%s** | **%s** | **%s** | **%s%%** |' % (format(n, ','), format(nt, ','), format(nb, ','), percent(b, nb)))
    return '\n'.join(out)

print(line('game', game, done & set(game)))
print(line('libs', lib, done & set(lib)))
if '--readme' in sys.argv:
    os.makedirs('docs/progress', exist_ok=True)
    open('docs/progress/game.svg', 'w').write(svg('Game code', game, 420))
    open('docs/progress/libraries.svg', 'w').write(svg('Libraries', lib, 200))
    open('docs/PROGRESS.md', 'w').write(
        '# Progress\n\nGenerated by `python3 tools/progress.py --readme`, together with the two pictures in the README. A function counts as\n'
        'matched when its source compiles to exactly the original bytes. The percentages, block sizes and green areas go by code\n'
        'bytes, not by number of functions.\n\n' + table('Game code', game) + '\n\n' + table('Libraries', lib) + '\n')
    print('docs/progress/*.svg and docs/PROGRESS.md updated')
