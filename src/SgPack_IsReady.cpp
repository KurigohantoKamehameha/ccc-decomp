#include "game/sg_pack.h"

extern "C" int SgPack_IsReady(SgPack *pack)
{
    return ((unsigned int)(pack->state ^ 4) < 1);
}
