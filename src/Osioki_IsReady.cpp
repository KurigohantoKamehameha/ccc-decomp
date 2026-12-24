#include "game/screen_state.h"
#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

extern "C" const ScreenStateFunc Osioki_UpdateMain_method;

int Osioki_IsReady(void)
{
    if ((*(int *)&g_Osioki) == 0) {
        return 0;
    }
    int result = Osioki_IsState((ScreenState *)((*(int *)&g_Osioki) + 764), Osioki_UpdateMain_method);
    return result;
}
