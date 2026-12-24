#include "game/screen_state.h"
struct O;
extern "C" bool MyRoom_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool MyRoom_IsState(const char *s, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return MyRoom_StateRefEquals((O *)s, &x);
}
