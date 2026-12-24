#include "game/edram_funcs.h"

extern "C" {
extern char D_EC000[];
extern char *g_EdramHeapBase;
unsigned int sceGeEdramGetAddr(void);

void Edram_Init(void)
{
    g_EdramHeapBase = (char *)((unsigned int)D_EC000 + sceGeEdramGetAddr());
    Edram_InitHeap();
}
}
