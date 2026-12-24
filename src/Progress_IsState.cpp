#include "game/screen_state.h"
struct O;
extern "C" bool Progress_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Progress_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Progress_StateRefEquals(s, &x);
}
