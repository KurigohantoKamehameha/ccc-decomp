#include "game/sg_pack.h"

extern "C" int SgPack_IsReady(SgPack* p0){  return ((unsigned int)(p0->state ^ 0x4) < 1); }
