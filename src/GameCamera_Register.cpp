#include "game/game_camera_funcs.h"
#include "game/task_funcs.h"

extern "C" int g_RootTask;

void GameCamera_Register(int p0)
{
    Task_AddChild((Task *)g_RootTask, (Task *)p0);
    Task_SetPriority((Task *)p0, 1);
    GameCamera_Reset((void *)p0);
}
