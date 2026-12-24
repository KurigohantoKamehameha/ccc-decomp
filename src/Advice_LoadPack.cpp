#include "game/screen_state.h"
#include "game/advice.h"
#include "game/advice_funcs.h"

extern "C" const ScreenStateFunc Bbc_LoadAssets_method;

void Advice_LoadPack(Advice *advice)
{
    Advice_SetState(&advice->state, Bbc_LoadAssets_method, 0);
}
