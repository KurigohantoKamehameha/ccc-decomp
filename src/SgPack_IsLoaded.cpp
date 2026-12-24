#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

int SgPack_IsLoaded(void)
{
    if (g_SgPack)
        return SgPack_IsReady((SgPack *)g_SgPack);
    return 0;
}
