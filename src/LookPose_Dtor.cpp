#include "game/look_pose_funcs.h"
#include "game/mem_funcs.h"

void LookPose_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
