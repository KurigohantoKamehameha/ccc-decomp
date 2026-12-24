#include "game/main_menu.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B7A74;

extern "C" StateOf<MainMenuParams> *MainMenuState_Ctor(StateOf<MainMenuParams> *s)
{
    s->state.current = D_089B7A74;
    s->state.previous = D_089B7A74;
    s->state.phase = 0;
    s->params.page = -1;
    s->params.f4 = 0.0f;
    return s;
}
