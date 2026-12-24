#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

void Bpt_Init(Bpt *bpt)
{
    bpt->state = 0;
    bpt->text = 0;
    bpt->icon = 2;
    Task_AddChild((Task *)g_RootTask, (Task *)bpt);
    Task_SetPriority((Task *)bpt, 7);
    Task_SetEnabled((Task *)bpt, 0);
}
