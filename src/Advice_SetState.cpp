#include "game/screen_state.h"
struct O;
extern "C" void Advice_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Advice_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Advice_SetStateRef((O *)screenState, &x, b);
}
