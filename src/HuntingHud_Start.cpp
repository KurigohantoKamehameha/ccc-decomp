#include "game/funcs.h"
#include "game/hunting_hud_funcs.h"
extern "C" int g_RootTask;
extern "C" int Task_SetPriority(int, int);

int HuntingHud_Start(int p0)
{
    Task_AddChild(g_RootTask, p0);
    int r1 = Task_SetPriority(p0, 0x7);
    return r1;
}
