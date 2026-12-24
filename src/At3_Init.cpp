#include "game/at3_funcs.h"
#include "game/heap_funcs.h"
#include "game/at3_globals.h"

extern "C" {
extern const char D_089BE830[1];
}

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(0), n, 2, align, D_089BE830, 0x9D);
}

int At3_Init(void)
{
    for (int i = 0; i < 2; i++) {
        g_At3StreamBuffers[i] = New(0x20002, 0x40);
        g_At3OutputBuffers[i] = New(0x8038, 0x10);
    }
    for (int k = 0; k < 2; k++) {
        g_At3Playing[k] = 0;
        g_At3Stopping[k] = 0;
        g_At3Volumes[k] = 0;
        g_At3Positions[k] = 0;
        g_At3States[k] = 0;
    }
    return 0;
}
