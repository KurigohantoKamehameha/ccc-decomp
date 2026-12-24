#include "game/sg.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"

void Sg_Close(void)
{
    if (g_Sg) {
        g_Sg->done = 1;
        g_Sg = 0;
    }
}
