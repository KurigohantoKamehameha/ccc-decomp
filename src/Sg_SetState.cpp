#include "game/screen_state.h"
struct O;
extern "C" void Sg_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Sg_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Sg_SetStateRef((O *)screenState, &x, b);
}
