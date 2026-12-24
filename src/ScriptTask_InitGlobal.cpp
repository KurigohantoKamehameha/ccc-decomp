#include "game/list_link_funcs.h"
#include "game/script_task_funcs.h"
#include "game/script_task_list_globals.h"

extern "C" char D_08A2A358[];
extern "C" int __record_needed_destruction(void *);

void ScriptTask_InitGlobal(void)
{
    ListLink_Init((&g_ScriptTaskList));
    __record_needed_destruction((&D_08A2A358));
}
