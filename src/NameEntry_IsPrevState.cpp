#include "game/screen_state.h"
struct O;
extern "C" bool NameEntry_PrevStateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool NameEntry_IsPrevState(void *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return NameEntry_PrevStateRefEquals((O *)s, &x);
}
