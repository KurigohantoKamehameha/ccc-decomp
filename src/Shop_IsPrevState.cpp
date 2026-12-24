#include "game/screen_state.h"
struct O;
extern "C" bool Shop_PrevStateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Shop_IsPrevState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Shop_PrevStateRefEquals(s, &x);
}
