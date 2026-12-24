#include "game/screen_state.h"
struct O;
extern "C" bool SvtSelect_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool SvtSelect_IsState(ScreenState *screenState, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return SvtSelect_StateRefEquals((O *)screenState, &x);
}
