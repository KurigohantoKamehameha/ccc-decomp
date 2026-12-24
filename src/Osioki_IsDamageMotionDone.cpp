#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"

int Osioki_IsDamageMotionDone(Osioki *osioki)
{
    return Layout_IsMotionStop(&osioki->hpLayout);
}
