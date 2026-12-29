#include "game/chara_model_pak_funcs.h"
#include "game/chara_model_pak_globals.h"
#include "game/heap_funcs.h"

int CharaModelPak_ArrayNew(int p0)
{
    int r0 = (int)Heap_Get(0x3);
    int r1 = (int)Heap_NewOrFail(
        (void *)r0, p0, 0x25, 0x10, (const char *)("p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h"), 0x9D);
    return r1;
}

void CharaModelPak_ArrayDelete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
