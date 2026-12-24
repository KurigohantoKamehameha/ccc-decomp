#include "game/effect_heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/effect_heap_globals.h"

extern "C" {
extern char *D_08AF08A8;
extern int D_08A2A3B4;

typedef struct Arena {
    void *self;
    int size;
    int magic;
} Arena;

void EffectHeap_Init(char *buf, int size)
{
    Arena *a;
    D_08AF08A8 = buf;
    D_08A2A3B4 = size;
    memset(D_08AF08A8, 0, D_08A2A3B4);
    a = (Arena *)D_08AF08A8;
    size = D_08A2A3B4;
    g_EffectHeap = (EffectHeapBlock *)a;
    a->size = size;
    a->self = a;
    a->magic = 0xBCBCBCBC;
}
}
