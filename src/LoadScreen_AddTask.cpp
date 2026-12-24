#include "game/funcs.h"
#include "game/load_screen_funcs.h"
extern "C" int g_RootTask;
extern "C" int Task_SetPriority(int, int);

int LoadScreen_AddTask(int p0)
{
    Task_AddChild(g_RootTask, p0);
    int result = Task_SetPriority(p0, 7);
    return result;
}
