typedef unsigned char u8; typedef unsigned u32;
extern u32 D_08A2B864[];
#define BYTE() (bits = (bits << 8) | *--src)
#define CP() (*--dst = *--p)
int func_089870C4(int unused, const u8 *src, int size, u8 *dst, int cap)
{
    u8 *end; u8 *start;  u32 bits; int cnt; int check;
    end = dst + cap; start = dst;  check = 1; if (start < src) check = 0; src += size; dst = end; bits = 0; cnt = 0;
    while (dst != start) {
        while (cnt < 25) { BYTE(); cnt += 8; }
        if ((bits & D_08A2B864[cnt--]) == 0) {
            if (check == 1 && dst - 1 < src) { dst = end; break; }
            *--dst = bits >> (cnt - 8); cnt -= 8;
        } else {
            int off, len, n; const u8 *p;
            off = (bits >> (cnt - 13)) & 0x1FFF; cnt -= 13;
            n = (bits >> (cnt - 2)) & 3; cnt -= 2;
            len = 0;
            if (n == 3) {
                n = (bits >> (cnt - 3)) & 7; cnt -= 3; len = 3;
                if (n == 7) {
                    n = (bits >> (cnt - 5)) & 31; cnt -= 5; len = 10;
                    if (n == 31) {
                        BYTE(); cnt += 8; n = (bits >> (cnt - 8)) & 255; cnt -= 8; len = 41;
                        if (n == 255) { len = 296; for (;;) { BYTE(); cnt += 8; n = (bits >> (cnt - 8)) & 255; cnt -= 8; if (n != 255) break; len += 255; } }
                    }
                }
            }
            len = len + n + 3;
            if (check == 1 && dst - len < src) { dst = end; break; }
            p = dst + off + 3;
            switch (len) {
            case 3: CP(); CP(); CP(); break;
            case 4: CP(); CP(); CP(); CP(); break;
            case 5: CP(); CP(); CP(); CP(); CP(); break;
            case 6: CP(); CP(); CP(); CP(); CP(); CP(); break;
            case 7: CP(); CP(); CP(); CP(); CP(); CP(); CP(); break;
            default: { const u8 *e = p - len; while (p > e) CP(); break; }
            }
        }
    }
    return end - dst;
}
