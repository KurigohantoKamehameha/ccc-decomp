#include "game/layout.h"

struct S { char p[0x1E0]; char layout[0x568]; int moving; };
extern "C" int Layout_IsMotionStop(void *);
extern "C" void Layout_Update(void *);
struct H { S *s; void *l; H(S *a) : s(a), l(a->layout) {} };
extern "C" void func_08858778(S *s)
{
    if (s->moving) {
        H saved(s);
        int end = Layout_IsMotionStop(saved.l);
        s = saved.s;
        Layout *m = (Layout *)saved.l;
        if (end)
            s->moving = 0;
        Layout_Update(m);
    }
}
