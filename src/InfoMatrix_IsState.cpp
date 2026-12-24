#include "game/screen_state.h"
struct O;
extern "C" bool InfoMatrix_StateRefEquals(struct O *, const struct MethodPtr *);

extern "C" bool InfoMatrix_IsState(struct O *s, struct MethodPtr v)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    return InfoMatrix_StateRefEquals(s, &x);
}
