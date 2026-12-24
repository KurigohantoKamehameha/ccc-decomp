#include "game/sg_pack.h"
#include "game/libc_funcs.h"
#include "game/sg_pack_funcs.h"

void *SgPack_Ctor(SgPack *pack)
{
    pack->imageId = -1;
    pack->state = 0;
    memset(pack, 0, 0x80);
    memset((SgPack *)((char *)&pack->texturePath), 0, 0x80);
    return pack;
}
