#include "game/screen_state.h"
struct O;
extern "C" void SvtSelect_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void SvtSelect_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SvtSelect_SetStateRef((O *)s, &x, b);
}
