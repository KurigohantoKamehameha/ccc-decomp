#include "game/mem_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/trigger_get_globals.h"

void TriggerGet_Open(void)
{
    if (g_TriggerGet != 0) {
        return;
    }
    int r0 = (int)Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    TriggerGet_Ctor((void *)r0);
    return;
}
