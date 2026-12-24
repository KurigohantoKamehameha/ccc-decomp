#include "game/actor_motion.h"
#include "game/look_at_funcs.h"
#include "game/mem_funcs.h"
#include "game/motion_keys_funcs.h"
extern "C" char LookAt_vtable[1];
extern "C" char D_08A2D478[1];

void LookAt_Dtor(ActorMotion *motion, int f)
{
    if (motion) {
        motion->vtable = (void *)LookAt_vtable;
        MotionKeys_Dtor((MotionKeys *)&motion->motionKeys, 2);
        motion->vtable = (void *)D_08A2D478;
        if (f & 1)
            Mem_Free(motion);
    }
}
