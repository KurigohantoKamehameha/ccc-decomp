#include "game/screen_state.h"
struct O;
extern "C" void DeadEnd_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void DeadEnd_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    DeadEnd_SetStateRef((O *)screenState, &x, b);
}
