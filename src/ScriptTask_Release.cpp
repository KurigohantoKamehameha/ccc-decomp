#include "game/script_task.h"
#include "game/script_task_funcs.h"

extern "C" int Script_Release(void *);

int ScriptTask_Release(ScriptTask *scriptTask)
{
    int r0 = Script_Release(((char *)scriptTask + 80));
    scriptTask->done = 0x1;
    return r0;
}
