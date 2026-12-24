#include "game/screen_state.h"
struct O;
extern "C" bool ItemMenu_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool ItemMenu_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return ItemMenu_StateRefEquals(s, &x);
}
