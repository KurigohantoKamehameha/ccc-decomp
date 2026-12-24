#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

int SgPack_GetImage(void)
{
    if (g_SgPack)
        return SgPack_GetImageId((SgPack *)g_SgPack);
    return -1;
}
