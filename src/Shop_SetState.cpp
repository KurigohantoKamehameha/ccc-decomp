#include "game/screen_state.h"
struct O;
extern "C" void Shop_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Shop_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Shop_SetStateRef((O *)s, &x, b);
}
