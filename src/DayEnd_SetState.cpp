#include "game/screen_state.h"
struct O;
extern "C" void DayEnd_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void DayEnd_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    DayEnd_SetStateRef(s, &x, b);
}
