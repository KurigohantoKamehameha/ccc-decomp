#include "game/motion_set_funcs.h"

extern "C" void MotionSet_Play(int a, int b, int c, int d, int e, float arg5)
{
    MotionSet_PlayFrom((MotionSet *)a, (MotionSet *)a, b, c, d, e, arg5);
}
