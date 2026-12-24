#include "game/layout.h"
#include "game/reizyu.h"
#include "game/layout_funcs.h"
#include "game/reizyu_funcs.h"

struct R {
    Reizyu *p;

    R(Reizyu *q) : p(q) {}
};

void Reizyu_Update(Reizyu *reizyu)
{
    R r(((Reizyu *)&reizyu->layout));
    if (Layout_IsMotionStop((Layout *)r.p))
        Reizyu_Close(r.p);
    else
        Layout_Update((Layout *)r.p);
}
