#include "game/screen_state.h"
struct O;
extern "C" void InfoMatPop_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void InfoMatPop_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    InfoMatPop_SetStateRef(s, &x, b);
}
