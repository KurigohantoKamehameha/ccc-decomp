#include "game/screen_state.h"
struct O;
extern "C" void InfoMatrix_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void InfoMatrix_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    InfoMatrix_SetStateRef((O *)screenState, &x, b);
}
