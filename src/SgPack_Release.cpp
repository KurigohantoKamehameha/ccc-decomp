#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

void SgPack_Release(void)
{
    if (g_SgPack)
        SgPack_Free((SgPack *)g_SgPack);
}
