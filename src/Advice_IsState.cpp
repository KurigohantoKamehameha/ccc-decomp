#include "game/screen_state.h"
struct O;
extern "C" bool Advice_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Advice_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Advice_StateRefEquals(s, &x);
}
