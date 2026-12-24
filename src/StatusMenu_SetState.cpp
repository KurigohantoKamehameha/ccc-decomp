#include "game/screen_state.h"
struct O;
extern "C" void StatusMenu_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void StatusMenu_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    StatusMenu_SetStateRef((O *)s, &x, b);
}
