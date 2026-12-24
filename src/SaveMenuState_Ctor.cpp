#include "game/save_menu.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B9070;

extern "C" StateOf<SaveMenuParams> *SaveMenuState_Ctor(StateOf<SaveMenuParams> *s)
{
    s->state.current = D_089B9070;
    s->state.previous = D_089B9070;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.f4 = 0;
    s->params.initialized = 0;
    s->params.f9 = 0;
    return s;
}
