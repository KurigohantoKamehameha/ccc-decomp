#include "game/motion_set.h"

extern "C" void Model_AdvanceMotion(void *);
extern "C" void Model_UpdateMotion(void *);
extern "C" int Model_IsMotionDone(void *);

extern "C" void MotionSet_Update(MotionSet *o, int on)
{
    if (on)
        Model_AdvanceMotion(o->model);
    else
        Model_UpdateMotion(o->model);
    if (Model_IsMotionDone(o->model))
        o->flags |= 2;
}
