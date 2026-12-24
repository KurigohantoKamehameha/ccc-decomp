#include "game/screen_state.h"
struct O;
extern "C" bool DayEnd_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool DayEnd_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return DayEnd_StateRefEquals(s, &x);
}
