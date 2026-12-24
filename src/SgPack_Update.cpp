#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

void SgPack_Update(void)
{
    if (g_SgPack)
        SgPack_UpdateLoad((SgPack *)g_SgPack);
}
