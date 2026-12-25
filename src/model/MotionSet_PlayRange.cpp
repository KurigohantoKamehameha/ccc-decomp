#include "game/motion_set_funcs.h"

extern "C" void MotionSet_PlayRange(
    MotionSet *motionSet, int b, int c, int d, int e, int f, float arg6, float arg7, float arg8, float arg9)
{
    MotionSet_PlayRangeFrom(motionSet, motionSet, b, c, d, e, f, arg6, arg7, arg8, arg9);
}
