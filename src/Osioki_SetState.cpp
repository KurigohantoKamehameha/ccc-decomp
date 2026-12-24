#include "game/screen_state.h"
struct O;
extern "C" void Osioki_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Osioki_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Osioki_SetStateRef((O *)s, &x, b);
}
