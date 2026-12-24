#include "game/screen_state.h"
struct O;
extern "C" bool Osioki_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Osioki_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Osioki_StateRefEquals((O *)s, &x);
}
