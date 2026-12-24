#include "game/funcs.h"
#include "game/protos.h"
#include "game/osioki.h"
extern "C" void Osioki_IsHpMotionDone(Osioki* s){ Layout_IsMotionStop(((char *)&s->hpLayout)); }
