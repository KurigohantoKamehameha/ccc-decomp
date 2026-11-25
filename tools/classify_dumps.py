#!/usr/bin/env python3
"""Replay the patch's dialogue detection on PPSSPP frame dumps (regression check).

usage: classify_dumps.py DUMP[:PIVOT] ...
PIVOT is the y the 2D layer was shrunk around when the dump was recorded
(272 = bottom, 136 = centre, 0 = untouched) so coordinates can be restored.
Keep in sync with classify_dialogue()/ccc43_draw() in patch/ccc43.c.
"""
import sys

from gedump import draws

S = 34 / 45


def classify(path, pivot):
    rows, tiles = [0] * 17, 0
    for d in draws(path):
        if 'nop' in d:
            continue
        if not d['through'] or (d['fb'] & 0x1FFFFF) >= 0x88000 or not d['bbox'] or d['i'] == 0:
            continue
        if d['vtype'] & 0xFFFFFF == 0x800102:          # render-target copy sprite
            continue
        x0, y0, x1, y1 = d['bbox']
        if pivot:
            y0, y1 = pivot + (y0 - pivot) / S, pivot + (y1 - pivot) / S
        if d['vtype'] & 0xFFFFFF == 0x800182 and round(x1 - x0) == 32 and round(y1 - y0) == 32 and y0 >= 150:
            tiles += 1
        if (x1 - x0) * (y1 - y0) >= 480 * 272 / 8:      # tints, fades, backdrops
            continue
        x0, x1 = max(0, int(x0)), min(480, int(x1))
        y0, y1 = max(0, int(y0)), min(272, int(y1))
        if x1 <= x0 or y1 <= y0:
            continue
        for r in range(y0 >> 4, ((y1 - 1) >> 4) + 1):
            for c in range(x0 >> 4, ((x1 - 1) >> 4) + 1):
                rows[r] |= 1 << c
    bottom = [bin(rows[r]).count('1') for r in range(12, 16)]
    top = sum(bin(rows[r]).count('1') for r in range(10))
    return all(b >= 29 for b in bottom) and top < 210 and tiles >= 40, bottom, top, tiles


if __name__ == '__main__':
    for arg in sys.argv[1:]:
        path, _, piv = arg.partition(':')
        dlg, bottom, top, tiles = classify(path, int(piv or 0))
        print('%-32s %-9s bottom=%s top=%d tiles=%d' % (path, 'DIALOGUE' if dlg else '-', bottom, top, tiles))
