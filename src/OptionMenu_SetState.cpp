#include "game/screen_state.h"
struct O;
extern "C" void OptionMenu_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void OptionMenu_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    OptionMenu_SetStateRef((O *)s, &x, b);
}
