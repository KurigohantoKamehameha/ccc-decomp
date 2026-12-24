#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/advice_globals.h"

void Advice_Close(void)
{
    if (g_Advice) {
        g_Advice->done = 1;
        g_Advice = 0;
    }
}
