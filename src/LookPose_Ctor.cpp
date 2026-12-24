#include "game/vec.h"
#include "game/look_pose.h"
#include "game/look_pose_funcs.h"
#include "game/vfpu_funcs.h"

LookPose *LookPose_Ctor(LookPose *state)
{
    state->id = -1;

    Mat44 *b = ((Mat44 *)&state->current[1]);
    Mat44 *c = ((Mat44 *)&state->current[2]);
    Mat44 *d = ((Mat44 *)&state->base);
    Mat44 *e = ((Mat44 *)&state->base[1]);
    Mat44 *f = ((Mat44 *)&state->base[2]);
    state->active = 0;
    Vfpu_Mat4Identity(((Mat44 *)&state->current));
    Vfpu_Mat4Identity(b);
    Vfpu_Mat4Identity(c);
    Vfpu_Mat4Identity(d);
    Vfpu_Mat4Identity(e);
    Vfpu_Mat4Identity(f);
    return state;
}
