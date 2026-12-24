#include "game/sg_pack_funcs.h"

extern "C" int g_SgPack;

void SgPack_Delete(void)
{
    if (g_SgPack == 0) {
        return;
    }
    SgPack_Dtor((void *)g_SgPack, 3);
    g_SgPack = 0;
}
