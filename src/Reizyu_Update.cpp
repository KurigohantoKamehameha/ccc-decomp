#include "game/layout.h"
#include "game/reizyu.h"

extern "C" int Layout_IsMotionStop(void *);
extern "C" void Reizyu_Close(Reizyu *);
extern "C" void Layout_Update(void *);

struct R {
    Reizyu *p;

    R(Reizyu *q) : p(q) {}
};

extern "C" void Reizyu_Update(Reizyu *reizyu)
{
    R r(((Reizyu *)&reizyu->layout));
    if (Layout_IsMotionStop(r.p))
        Reizyu_Close(r.p);
    else
        Layout_Update(r.p);
}
