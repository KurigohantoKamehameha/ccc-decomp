#include "game/actor_motion.h"
#include "game/look_at_funcs.h"

extern "C" {
int LookAt_IsActive(ActorMotion *motion)
{
    int temp_a1;
    int temp_a3;
    int var_a2;
    var_a2 = 0;
    if (((((motion->state != (-1)) && (motion->disabled != 1)) && (motion->held != 1)) &&
            (((temp_a3 = *((int *)(((signed char *)motion->actor) + 0x14)), (temp_a3 < 0x39) != 0)) ||
                (temp_a3 >= 0x98))) &&
        (((motion->x.current != 0.0f) || (motion->y.current != 0.0f)) || (motion->state != 3))) {
        var_a2 = 1;
    }
    return var_a2 & 0xFF;
}
}
