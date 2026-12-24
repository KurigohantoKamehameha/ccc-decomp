#include "game/screen_state.h"
struct O;
extern "C" void SgDir_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void SgDir_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SgDir_SetStateRef((O *)s, &x, b);
}
