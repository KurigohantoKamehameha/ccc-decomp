#include "game/actor.h"

extern "C" int CharaRotationList_Clear(void*);
extern "C" int func_08808F14(Actor* p0){ p0->resource.rotations = 0; int r0 = CharaRotationList_Clear(((char*)p0 + 1568)); return r0; }
