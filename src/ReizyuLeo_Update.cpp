#include "game/layout.h"
#include "game/reizyu.h"

extern "C" int Layout_IsMotionStop(void *);
extern "C" void ReizyuLeo_Close(ReizyuLeo *);
extern "C" void Layout_Update(void *);

struct R {
    ReizyuLeo *p;

    R(ReizyuLeo *q) : p(q) {}
};

extern "C" void ReizyuLeo_Update(ReizyuLeo *leo)
{
    R r(((ReizyuLeo *)&leo->layout));
    if (Layout_IsMotionStop(r.p))
        ReizyuLeo_Close(r.p);
    else
        Layout_Update(r.p);
}
