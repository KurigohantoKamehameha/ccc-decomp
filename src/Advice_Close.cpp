#include "game/advice.h"
#include "game/advice_funcs.h"

extern "C" Advice *g_Advice;

void Advice_Close(void)
{
    if (g_Advice) {
        g_Advice->done = 1;
        g_Advice = 0;
    }
}
