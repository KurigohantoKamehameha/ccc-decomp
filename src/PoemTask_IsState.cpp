#include "game/screen_state.h"
struct O;
extern "C" bool PoemTask_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool PoemTask_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return PoemTask_StateRefEquals((O *)s, &x);
}
