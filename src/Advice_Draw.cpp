#include "game/screen_state.h"
#include "game/layout.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/layout_funcs.h"

extern "C" const ScreenStateFunc Advice_UpdateMotion_method;

void Advice_Draw(Advice *advice)
{
    int result = Advice_IsState(&advice->state, Advice_UpdateMotion_method);
    if (result == 0) {
        return;
    }
    Layout_Draw((Layout *)((char *)&advice->layout));
}
