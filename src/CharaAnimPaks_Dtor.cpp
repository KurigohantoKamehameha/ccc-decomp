#include "game/chara_anim_paks_funcs.h"
#include "game/mem_funcs.h"

void CharaAnimPaks_Dtor(CharaAnimPaks *charaAnimPaks, int p1)
{
    if (charaAnimPaks == 0) {
        return;
    }
    CharaAnimPaks_Release(charaAnimPaks);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(charaAnimPaks));
}
