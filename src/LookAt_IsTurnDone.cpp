#include "game/actor_motion.h"
#include "game/look_at_funcs.h"
#include "game/look_turn_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int LookAt_IsTurnDone(ActorMotion *motion)
{
    int var_s1;

    var_s1 = 0;
    if ((LookTurn_IsDone(&motion->y) != 0) && (LookTurn_IsDone(&motion->x) != 0)) {
        var_s1 = 1;
    }
    return var_s1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
