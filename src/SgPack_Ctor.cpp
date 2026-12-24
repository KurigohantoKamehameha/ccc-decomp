#include "game/sg_pack.h"

extern "C" int memset(SgPack *, int, int);

extern "C" void *SgPack_Ctor(SgPack *pack)
{
    pack->imageId = -1;
    pack->state = 0;
    memset(pack, 0, 0x80);
    memset((SgPack *)((char *)&pack->texturePath), 0, 0x80);
    return pack;
}
