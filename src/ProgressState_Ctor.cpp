#include "game/progress.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B8A44;

extern "C" StateOf<ProgressParams> *ProgressState_Ctor(StateOf<ProgressParams> *s)
{
    s->state.current = D_089B8A44;
    s->state.previous = D_089B8A44;
    s->state.phase = 0;
    s->params.finished = 0;
    return s;
}
