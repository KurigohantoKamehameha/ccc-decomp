#include "game/screen_state.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"

extern "C" const ScreenStateFunc Osioki_UpdateClose_method;

void Osioki_StartClose(Osioki *osioki)
{
    int result = Osioki_GetModeDone(osioki);
    if (result == 0) {
        return;
    }
    Osioki_SetState(&osioki->state, Osioki_UpdateClose_method, 0);
}
