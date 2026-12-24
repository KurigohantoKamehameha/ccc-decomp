#include "game/actor_motion.h"

#ifdef __cplusplus
extern "C" {
#endif
int LookTurn_IsDone(int);

int LookAt_IsTurnDone(ActorMotion *motion)
{
    int var_s1;

    var_s1 = 0;
    if ((LookTurn_IsDone((int)&motion->y) != 0) && (LookTurn_IsDone((int)&motion->x) != 0)) {
        var_s1 = 1;
    }
    return var_s1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
