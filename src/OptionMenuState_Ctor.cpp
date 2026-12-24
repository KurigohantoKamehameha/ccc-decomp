#include "game/option_menu.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B8860;

extern "C" StateOf<OptionMenuParams> *OptionMenuState_Ctor(StateOf<OptionMenuParams> *s)
{
    s->state.current = D_089B8860;
    s->state.previous = D_089B8860;
    s->state.phase = 0;
    s->params.started = 0;
    s->params.finished = 0;
    return s;
}
