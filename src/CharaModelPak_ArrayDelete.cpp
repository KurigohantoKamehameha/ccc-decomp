#include "game/chara_model_pak_funcs.h"
#include "game/heap_funcs.h"

void CharaModelPak_ArrayDelete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
