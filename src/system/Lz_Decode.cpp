#include "game/addr.h"
#include "game/heap_funcs.h"
#include "game/lz_funcs.h"
#ifdef CCC_BIG_ENDIAN
#include "turn.h"
#endif

extern "C" {
extern unsigned char g_LzWindow[0x1000];

static inline void ReadByte(const unsigned char *src, int *out)
{
    *out = *src;
}

unsigned char *Lz_Decode(unsigned char *src, int size, int *outSize, void *(*create)(int, int), Addr arg4)
{
    int i, j, k, ringPos, byte;
    unsigned int flags;
    int total;
    unsigned char *out, *dst;
    src++;
    size--;
    src++;
    size--;
    src++;
    size--;
    src++;
    size--;
#ifdef CCC_BIG_ENDIAN
    total = Turn_Read4(src);
#else
    total = *(int *)src;
#endif
    src += 4;
    size -= 4;
    if (create)
        out = (unsigned char *)create(total, 0x10);
    else
        out = (unsigned char *)Heap_NewOrFail(
            Heap_Get(HEAP_GAME), total, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_cmpd.cpp", 0x3D);
    dst = out;
    for (i = 0; i < 0xFEE; i++)
        g_LzWindow[i] = 0;
    ringPos = 0xFEE;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            if (size == 0)
                break;
            ReadByte(src, &byte);
            src++;
            size--;
            flags = byte | 0xFF00;
        }
        if (flags & 1) {
            if (size == 0)
                break;
            ReadByte(src, &byte);
            src++;
            size--;
            *dst++ = byte;
            g_LzWindow[ringPos++] = byte;
            ringPos &= 0xFFF;
        } else {
            if (size == 0)
                break;
            ReadByte(src, &i);
            src++;
            size--;
            if (size == 0)
                break;
            ReadByte(src, &j);
            src++;
            size--;
            i |= (j & 0xF0) << 4;
            j = (j & 0xF) + 2;
            for (k = 0; k <= j; k++) {
                byte = g_LzWindow[(i + k) & 0xFFF];
                *dst++ = byte;
                g_LzWindow[ringPos++] = byte;
                ringPos &= 0xFFF;
            }
        }
    }
#ifdef CCC_BIG_ENDIAN
    // What is inside is always a pack.
    Turn_File(".pak", out, total);
#endif
    if (outSize)
        *outSize = total;
    return out;
}
}
