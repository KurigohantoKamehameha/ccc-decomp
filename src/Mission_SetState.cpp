#include "game/screen_state.h"
struct O;
extern "C" void Mission_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Mission_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Mission_SetStateRef(s, &x, b);
}
