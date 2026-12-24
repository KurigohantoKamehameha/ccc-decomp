#include "game/screen_state.h"
struct Advice;
struct O;
extern "C" bool Advice_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Advice_IsState(Advice *advice, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Advice_StateRefEquals((O *)advice, &x);
}
