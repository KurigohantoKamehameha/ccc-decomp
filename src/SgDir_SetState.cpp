#include "game/screen_state.h"
#include "game/sg_dir_funcs.h"
struct O;

extern "C" void SgDir_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    SgDir_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
