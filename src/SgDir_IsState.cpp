#include "game/screen_state.h"
struct O;
extern "C" bool SgDir_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool SgDir_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return SgDir_StateRefEquals(s, &x);
}
