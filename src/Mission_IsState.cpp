#include "game/screen_state.h"
struct Mission;
struct O;
extern "C" bool Mission_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Mission_IsState(Mission *mission, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Mission_StateRefEquals((O *)mission, &x);
}
