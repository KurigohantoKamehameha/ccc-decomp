#include "game/mem_funcs.h"
#include "game/trigger_use_funcs.h"

extern "C" int g_TriggerUse;

void TriggerUse_Open(void)
{
    if (g_TriggerUse != 0) {
        return;
    }
    int r0 = (int)Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    TriggerUse_Ctor((void *)r0);
    return;
}
