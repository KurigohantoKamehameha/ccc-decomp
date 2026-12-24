#include "game/funcs.h"
extern "C" int g_RootTask;
extern "C" int Task_SetPriority(int, int);

extern "C" int LoadScreen_AddTask(int p0)
{
    Task_AddChild(g_RootTask, p0);
    int result = Task_SetPriority(p0, 7);
    return result;
}
