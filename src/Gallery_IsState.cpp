#include "game/screen_state.h"
struct O;
extern "C" bool Gallery_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Gallery_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Gallery_StateRefEquals(s, &x);
}
