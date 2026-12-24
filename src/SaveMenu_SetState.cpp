#include "game/screen_state.h"
struct O;
extern "C" void SaveMenu_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void SaveMenu_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SaveMenu_SetStateRef(s, &x, b);
}
