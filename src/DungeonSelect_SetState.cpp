#include "game/screen_state.h"
#include "game/dungeon_select_funcs.h"
struct O;

extern "C" void DungeonSelect_SetState(void *s, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    DungeonSelect_SetStateRef((ScreenStateRef *)((O *)s), &x, b);
}
