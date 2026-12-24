#include "game/screen_state.h"
struct O;
extern "C" bool OptionMenu_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool OptionMenu_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return OptionMenu_StateRefEquals(s, &x);
}
