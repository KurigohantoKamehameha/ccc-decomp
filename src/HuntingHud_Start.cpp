#include "game/hunting_hud_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

void HuntingHud_Start(int p0)
{
    Task_AddChild((Task *)g_RootTask, (Task *)p0);
    Task_SetPriority((Task *)p0, 0x7);
}
