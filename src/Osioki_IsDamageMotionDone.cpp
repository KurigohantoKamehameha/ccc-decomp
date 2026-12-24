#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"

void Osioki_IsDamageMotionDone(Osioki *osioki)
{
    Layout_IsMotionStop(&osioki->hpLayout);
}
