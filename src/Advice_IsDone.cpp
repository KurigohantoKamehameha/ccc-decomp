#include "game/advice_funcs.h"

extern "C" int g_Advice;

int Advice_IsDone(void)
{
    if (g_Advice != 0) {
        return 0;
    }
    return 1;
}
