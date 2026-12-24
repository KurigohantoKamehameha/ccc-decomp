#include "game/script_task.h"

extern "C" int Script_Release(void *);

extern "C" int ScriptTask_Release(ScriptTask *p0)
{
    int r0 = Script_Release(((char *)p0 + 80));
    p0->done = 0x1;
    return r0;
}
