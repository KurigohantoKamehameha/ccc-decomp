#include "game/screen_state.h"
struct O;
extern "C" void Progress_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Progress_SetState(struct O *s, struct MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Progress_SetStateRef(s, &x, b);
}
