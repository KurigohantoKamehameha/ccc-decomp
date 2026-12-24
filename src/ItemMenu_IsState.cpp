#include "game/screen_state.h"
struct O;
extern "C" bool ItemMenu_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool ItemMenu_IsState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return ItemMenu_StateRefEquals((O *)s, &x);
}
