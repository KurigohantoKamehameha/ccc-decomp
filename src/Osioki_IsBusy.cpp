#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

int Osioki_IsBusy(void)
{
    if (g_Osioki == 0) {
        return 0;
    }
    int result = Osioki_GetModeDone((void *)g_Osioki);
    return ((unsigned int)result < 1);
}
