#include "game/funcs.h"
#include "game/protos.h"
struct S { char pad[0x290]; char v[4]; };
extern "C" void func_08898888(S* s){ Layout_IsMotionStop(s->v); }
