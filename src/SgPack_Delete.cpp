#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"

void SgPack_Delete(void)
{
    if (g_SgPack == 0) {
        return;
    }
    SgPack_Dtor((void *)g_SgPack, 3);
    g_SgPack = 0;
}
