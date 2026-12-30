#include "game/chara_model_pak_funcs.h"
#include "game/chara_model_pak_globals.h"
#include "game/heap_funcs.h"

void *CharaModelPak_ArrayNew(int size)
{
    return Heap_NewOrFail(Heap_Get(3), size, 0x25, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9D);
}

void CharaModelPak_ArrayDelete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
