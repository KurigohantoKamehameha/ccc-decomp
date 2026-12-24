#include "game/layout.h"
#include "game/reizyu.h"
#include "game/layout_funcs.h"
#include "game/reizyu_leo_funcs.h"

struct R {
    ReizyuLeo *p;

    R(ReizyuLeo *q) : p(q) {}
};

void ReizyuLeo_Update(ReizyuLeo *leo)
{
    R r(((ReizyuLeo *)&leo->layout));
    if (Layout_IsMotionStop((Layout *)r.p))
        ReizyuLeo_Close(r.p);
    else
        Layout_Update((Layout *)r.p);
}
