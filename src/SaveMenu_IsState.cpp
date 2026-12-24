#include "game/screen_state.h"
struct O;
extern "C" bool SaveMenu_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool SaveMenu_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return SaveMenu_StateRefEquals((O *)s, &x);
}
