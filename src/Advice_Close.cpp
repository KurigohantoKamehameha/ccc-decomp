#include "game/advice.h"

extern "C" Advice *g_Advice;

extern "C" void Advice_Close(void)
{
    if (g_Advice) {
        g_Advice->done = 1;
        g_Advice = 0;
    }
}
