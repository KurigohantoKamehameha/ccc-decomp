#include "game/screen_state.h"
struct O;
extern "C" bool Shop_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Shop_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Shop_StateRefEquals((O *)s, &x);
}
