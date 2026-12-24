#include "game/sg_pack.h"
#include "game/sg_pack_funcs.h"

int SgPack_IsReady(SgPack *pack)
{
    return ((unsigned int)(pack->state ^ 4) < 1);
}
