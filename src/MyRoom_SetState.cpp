#include "game/screen_state.h"
#include "game/my_room_funcs.h"
struct O;

extern "C" void MyRoom_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    MyRoom_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
