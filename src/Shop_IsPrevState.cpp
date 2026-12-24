#include "game/screen_state.h"
struct O;
extern "C" bool Shop_PrevStateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Shop_IsPrevState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Shop_PrevStateRefEquals((O *)s, &x);
}
