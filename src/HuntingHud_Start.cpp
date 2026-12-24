#include "game/funcs.h"
extern "C" int g_RootTask;
extern "C" int Task_SetPriority(int, int);

extern "C" int HuntingHud_Start(int p0)
{
    Task_AddChild(g_RootTask, p0);
    int r1 = Task_SetPriority(p0, 0x7);
    return r1;
}
