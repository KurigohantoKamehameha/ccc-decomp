#include "game/screen_state.h"
struct O;
extern "C" bool DayEnd_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool DayEnd_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return DayEnd_StateRefEquals((O *)s, &x);
}
