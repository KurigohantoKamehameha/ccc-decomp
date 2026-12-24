#include "game/screen_state.h"
struct O;
extern "C" bool Shop_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Shop_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Shop_StateRefEquals(s, &x);
}
