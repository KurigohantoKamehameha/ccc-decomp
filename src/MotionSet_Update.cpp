#include "game/motion_set.h"

extern "C" void Model_AdvanceMotion(void *);
extern "C" void Model_UpdateMotion(void *);
extern "C" int Model_IsMotionDone(void *);

extern "C" void MotionSet_Update(MotionSet *motionSet, int on)
{
    if (on)
        Model_AdvanceMotion(motionSet->model);
    else
        Model_UpdateMotion(motionSet->model);
    if (Model_IsMotionDone(motionSet->model))
        motionSet->flags |= 2;
}
