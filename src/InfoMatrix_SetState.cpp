#include "game/screen_state.h"
#include "game/info_matrix_funcs.h"
struct O;

extern "C" void InfoMatrix_SetState(ScreenState *screenState, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    InfoMatrix_SetStateRef((ScreenStateRef *)((O *)screenState), &x, b);
}
