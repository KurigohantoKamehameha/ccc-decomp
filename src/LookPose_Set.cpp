#include "game/look_pose.h"

extern "C" int memcpy(void *, int, int);

extern "C" int LookPose_Set(LookPose *pose, int p1, int p2, int p3)
{
    memcpy(((char *)&pose->base), p1, 0x40);
    memcpy(((char *)&pose->base[1]), p2, 0x40);
    memcpy(((char *)&pose->base[2]), p3, 0x40);
    memcpy((void *)pose, p1, 0x40);
    memcpy(((char *)&pose->current[1]), p2, 0x40);
    int result = memcpy(((char *)&pose->current[2]), p3, 0x40);
    pose->active = 1;
    return result;
}
