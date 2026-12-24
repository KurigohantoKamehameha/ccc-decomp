#include "game/sg_pack_funcs.h"

extern "C" void *g_SgPack;

int SgPack_IsLoaded(void)
{
    if (g_SgPack)
        return SgPack_IsReady((SgPack *)g_SgPack);
    return 0;
}
