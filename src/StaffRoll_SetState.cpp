#include "game/screen_state.h"
#include "game/staff_roll_funcs.h"
struct O;

extern "C" void StaffRoll_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    StaffRoll_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
