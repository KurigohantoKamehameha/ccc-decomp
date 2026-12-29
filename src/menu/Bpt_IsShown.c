#include "game/bpt.h"
#include "game/bpt_globals.h"
#include "game/task_funcs.h"

typedef unsigned char uchar;

uchar Bpt_IsShown(void)
{
    if (g_Bpt == 0 || g_Bpt->state == 2) {
        return 0;
    }
    Task_IsEnabled(g_Bpt);
}
