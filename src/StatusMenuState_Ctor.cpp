#include "game/status_menu.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089BB118;

extern "C" StateOf<StatusMenuParams> *StatusMenuState_Ctor(StateOf<StatusMenuParams> *s)
{
    s->state.current = D_089BB118;
    s->state.previous = D_089BB118;
    s->state.phase = 0;
    s->params.started = 0;
    return s;
}
