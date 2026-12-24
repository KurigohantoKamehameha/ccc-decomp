#include "game/look_pose.h"
#include "game/libc_funcs.h"
#include "game/look_pose_funcs.h"

int LookPose_Set(LookPose *pose, int p1, int p2, int p3)
{
    memcpy(((char *)&pose->base), (const void *)p1, 0x40);
    memcpy(((char *)&pose->base[1]), (const void *)p2, 0x40);
    memcpy(((char *)&pose->base[2]), (const void *)p3, 0x40);
    memcpy((void *)pose, (const void *)p1, 0x40);
    memcpy(((char *)&pose->current[1]), (const void *)p2, 0x40);
    int result = (int)memcpy(((char *)&pose->current[2]), (const void *)p3, 0x40);
    pose->active = 1;
    return result;
}
