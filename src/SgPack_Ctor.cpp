#include "game/sg_pack.h"

extern "C" int memset(SgPack*, int, int);
extern "C" void* SgPack_Ctor(SgPack* p0){ p0->imageId = -1; p0->state = 0; memset(p0, 0, 0x80); memset((SgPack*)((char*)p0 + 128), 0, 0x80); return p0; }
