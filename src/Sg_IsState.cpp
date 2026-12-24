#include "game/screen_state.h"
struct O;
extern "C" bool Sg_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Sg_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Sg_StateRefEquals(s, &x);
}
