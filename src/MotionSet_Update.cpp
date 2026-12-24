#include "game/motion_set.h"
#include "game/model_funcs.h"
#include "game/motion_set_funcs.h"

void MotionSet_Update(MotionSet *motionSet, int on)
{
    if (on)
        Model_AdvanceMotion((Model *)motionSet->model);
    else
        Model_UpdateMotion((Model *)motionSet->model);
    if (Model_IsMotionDone((Model *)motionSet->model))
        motionSet->flags |= 2;
}
