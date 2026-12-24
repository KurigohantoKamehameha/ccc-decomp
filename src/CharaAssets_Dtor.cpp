#include "game/chara_assets_funcs.h"
#include "game/mem_funcs.h"

void CharaAssets_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
