#include "game/funcs.h"
#include "game/protos.h"
struct S { char pad[0x50]; char v[4]; };
extern "C" void EventUI_IsMotionDone(S* s){ Layout_IsMotionStop(s->v); }
