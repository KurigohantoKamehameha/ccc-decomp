#include "game/screen_state.h"
#include "game/osioki_funcs.h"

extern "C" int g_Osioki;
extern "C" const ScreenStateFunc Osioki_UpdateMain_method;

int Osioki_IsReady(void)
{
    if (g_Osioki == 0) {
        return 0;
    }
    int result = Osioki_IsState((ScreenState *)(g_Osioki + 764), Osioki_UpdateMain_method);
    return result;
}
