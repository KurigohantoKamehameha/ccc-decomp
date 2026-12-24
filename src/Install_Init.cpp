#include "game/funcs.h"
#include "game/install.h"

extern "C" {
typedef struct Ent {
    signed char b[13];
    unsigned char d;
    signed char e[2];
} Ent;

extern void *memset(void *, int, unsigned int);

Install *Install_Init(Install *t, Ent *src, int n)
{
    int i;
    t->entries = 0;
    t->entryCount = 0;
    t->status = -1;
    if (n > 0 && (t->entries = Mem_NewArray(n * sizeof(Ent))) != 0) {
        t->entryCount = n;
        for (i = 0; i < n; i++)
            ((Ent *)t->entries)[i] = src[i];
    }
    {
        int size = 0x598;
        memset(t, 0, 0x598);
        t->size = size;
    }
    t->language = 0;
    t->buttonSwap = 0;
    t->graphicsThread = 0x12;
    t->accessThread = 0x14;
    t->fontThread = 0x13;
    t->soundThread = 0x11;
    t->active = 1;
    t->currentFile = ((Ent *)t->entries);
    t->currentIndex = t->entryCount;
    return t;
}
}
