#include "game/beginning_funcs.h"
#include "game/mem_funcs.h"
#include "game/beginning_globals.h"

void Beginning_Open(void)
{
    if (g_Beginning != 0) {
        return;
    }
    int r0 = (int)Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    Beginning_Ctor((void *)r0);
    return;
}
