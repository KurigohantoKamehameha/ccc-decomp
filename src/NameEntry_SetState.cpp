#include "game/screen_state.h"
struct O;
extern "C" void NameEntry_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void NameEntry_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    NameEntry_SetStateRef((O *)s, &x, b);
}
