#include "game/edram_funcs.h"
#include "game/edram_globals.h"

extern "C" {
extern char D_EC000[];
unsigned int sceGeEdramGetAddr(void);

void Edram_Init(void)
{
    g_EdramHeapBase = (char *)((unsigned int)D_EC000 + sceGeEdramGetAddr());
    Edram_InitHeap();
}
}
