#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

int SgPack_Request(void)
{
    if (g_SgPack)
        return SgPack_StartLoad((SgPack *)g_SgPack);
    return 0;
}
