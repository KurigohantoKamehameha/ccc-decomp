#include "game/sg_pack_funcs.h"

extern "C" void *g_SgPack;

void SgPack_Update(void)
{
    if (g_SgPack)
        SgPack_UpdateLoad((SgPack *)g_SgPack);
}
