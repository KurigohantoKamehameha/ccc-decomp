#include "game/funcs.h"
extern "C" int g_RootTask;
extern "C" int Task_SetPriority(int, int);
extern "C" int GameCamera_Reset(int);

extern "C" int GameCamera_Register(int p0)
{
    Task_AddChild(g_RootTask, p0);
    Task_SetPriority(p0, 1);
    int result = GameCamera_Reset(p0);
    return result;
}
