#include "game/advice_funcs.h"
#include "game/advice_globals.h"

int Advice_IsDone(void)
{
    if (g_Advice != 0) {
        return 0;
    }
    return 1;
}
