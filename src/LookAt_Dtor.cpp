#include "game/funcs.h"
#include "game/actor_motion.h"
extern "C" char LookAt_vtable[1];
extern "C" char D_08A2D478[1];
extern "C" void MotionKeys_Dtor(void *, int);

extern "C" void LookAt_Dtor(struct ActorMotion *motion, int f)
{
    if (motion) {
        motion->vtable = (void *)LookAt_vtable;
        MotionKeys_Dtor(&motion->motionKeys, 2);
        motion->vtable = (void *)D_08A2D478;
        if (f & 1)
            Mem_Free(motion);
    }
}
