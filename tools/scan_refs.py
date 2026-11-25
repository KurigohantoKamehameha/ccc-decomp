#!/usr/bin/env python3
"""Find code locations referencing the engine's embedded source-file path strings (lui/addiu pairs)."""
import re, struct, sys

BASE = 0x08804000      # PPSSPP load address of FATE_MAIN
TEXT_OFF = 0xA0        # file offset of the loadable segment
TEXT_SIZE = 0x1A27AC

def main(path):
    d = open(path, 'rb').read()
    t = d[TEXT_OFF:TEXT_OFF + TEXT_SIZE]
    strs = {m.start() - TEXT_OFF: m.group().decode(errors='replace')
            for m in re.finditer(rb'p:/Game2/Fate/Fate/[^\x00]*', d)}
    words = struct.unpack_from('<%dI' % (TEXT_SIZE // 4), t)
    refs = {}
    for i, w in enumerate(words):
        if w >> 26 != 0x0F:          # lui
            continue
        rt, hi = (w >> 16) & 31, w & 0xFFFF
        for k in range(1, 12):
            if i + k >= len(words):
                break
            w2 = words[i + k]
            if w2 >> 26 == 0x09 and ((w2 >> 21) & 31) == rt:   # addiu from same reg
                lo = struct.unpack('<h', struct.pack('<H', w2 & 0xFFFF))[0]
                a = (hi << 16) + lo
                if a in strs:
                    refs.setdefault(strs[a], []).append(BASE + i * 4)
                break
    for s, v in sorted(refs.items()):
        print(s.split('Fate/Fate/')[-1], ' '.join(hex(x) for x in v[:8]))

if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else 'bin/jp_dump.bin')
