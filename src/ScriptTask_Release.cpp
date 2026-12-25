#include "game/script_task.h"
#include "game/script_task_funcs.h"

extern "C" int Script_Release(void *);

void ScriptTask_Release(ScriptTask *scriptTask)
{
    Script_Release(((char *)scriptTask + 80));
    scriptTask->done = 0x1;
}
