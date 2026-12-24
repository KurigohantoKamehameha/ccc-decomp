#include "game/sg_pack_funcs.h"

extern "C" void *g_SgPack;

void SgPack_Release(void)
{
    if (g_SgPack)
        SgPack_Free((SgPack *)g_SgPack);
}
