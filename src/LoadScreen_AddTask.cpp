#include "game/load_screen_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

void LoadScreen_AddTask(int p0)
{
    Task_AddChild((Task *)g_RootTask, (Task *)p0);
    Task_SetPriority((Task *)p0, 7);
}
