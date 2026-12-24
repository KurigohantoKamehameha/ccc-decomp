#include "game/screen_state.h"
struct Progress;
struct O;
extern "C" bool Progress_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool Progress_IsState(Progress *progress, MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return Progress_StateRefEquals((O *)progress, &x);
}
