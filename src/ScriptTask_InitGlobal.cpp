#include "game/list_link_funcs.h"
#include "game/script_task_funcs.h"

extern "C" char g_ScriptTaskList[];
extern "C" char D_08A2A358[];
extern "C" int __record_needed_destruction(void *);

int ScriptTask_InitGlobal(void)
{
    ListLink_Init((&g_ScriptTaskList));
    int r1 = __record_needed_destruction((&D_08A2A358));
    return r1;
}
