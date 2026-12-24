#include "game/script_task.h"

extern "C" int Script_Release(void *);

extern "C" int ScriptTask_Release(ScriptTask *scriptTask)
{
    int r0 = Script_Release(((char *)scriptTask + 80));
    scriptTask->done = 0x1;
    return r0;
}
