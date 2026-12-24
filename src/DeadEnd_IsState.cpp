#include "game/screen_state.h"
struct O;
extern "C" bool DeadEnd_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool DeadEnd_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return DeadEnd_StateRefEquals((O *)s, &x);
}
