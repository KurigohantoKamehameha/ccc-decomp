#include "game/funcs.h"
#include "game/protos.h"
struct S { char pad[0x120]; char v[4]; };
extern "C" void MainMenu_IsReturnDone(S* s){ Layout_IsMotionStop(s->v); }
