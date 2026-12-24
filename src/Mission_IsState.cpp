#include "game/screen_state.h"
struct O;
extern "C" bool Mission_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Mission_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Mission_StateRefEquals(s, &x);
}
