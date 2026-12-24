#include "game/screen_state.h"
struct O;
extern "C" bool NameEntry_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool NameEntry_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return NameEntry_StateRefEquals(s, &x);
}
