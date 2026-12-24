#include "game/osioki.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B8B88;

extern "C" StateOf<OsiokiParams> *OsiokiState_Ctor(StateOf<OsiokiParams> *s)
{
    s->state.current = D_089B8B88;
    s->state.previous = D_089B8B88;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.cursorState = 0;
    s->params.ready = 1;
    return s;
}
