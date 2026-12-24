#include "game/screen_state.h"
#include "game/advice.h"
#include "game/advice_funcs.h"

extern "C" const ScreenStateFunc Advice_Finish_method;

void Advice_ReleasePack(Advice *advice)
{
    Advice_SetState(&advice->state, Advice_Finish_method, 0);
}
