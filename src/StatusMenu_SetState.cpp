#include "game/screen_state.h"
struct O;
extern "C" void StatusMenu_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void StatusMenu_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    StatusMenu_SetStateRef(s, &x, b);
}
