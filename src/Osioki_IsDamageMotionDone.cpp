#include "game/funcs.h"
#include "game/protos.h"
#include "game/osioki.h"

extern "C" void Osioki_IsDamageMotionDone(Osioki *osioki)
{
    Layout_IsMotionStop(((char *)&osioki->hpLayout));
}
