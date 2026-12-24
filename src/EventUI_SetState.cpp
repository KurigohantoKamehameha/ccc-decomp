#include "game/screen_state.h"
#include "game/event_ui_funcs.h"
struct O;

extern "C" void EventUI_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    EventUI_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
