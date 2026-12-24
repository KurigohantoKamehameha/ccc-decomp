#include "game/sg_pack_funcs.h"

extern "C" void *g_SgPack;

int SgPack_Request(void)
{
    if (g_SgPack)
        return SgPack_StartLoad((SgPack *)g_SgPack);
    return 0;
}
