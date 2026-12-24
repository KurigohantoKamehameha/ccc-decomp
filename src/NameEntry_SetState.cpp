#include "game/screen_state.h"
#include "game/name_entry_funcs.h"
struct O;

extern "C" void NameEntry_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    NameEntry_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
