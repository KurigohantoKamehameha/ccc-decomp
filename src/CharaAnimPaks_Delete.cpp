#include "game/chara_anim_paks_funcs.h"
#include "game/heap_funcs.h"

void CharaAnimPaks_Delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}
