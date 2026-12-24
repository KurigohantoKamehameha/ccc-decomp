#include "game/dead_end.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B4D8C;

extern "C" StateOf<DeadEndParams> *DeadEndState_Ctor(StateOf<DeadEndParams> *s)
{
    s->state.current = D_089B4D8C;
    s->state.previous = D_089B4D8C;
    s->state.phase = 0;
    s->params.busy = 1;
    s->params.finished = 0;
    return s;
}
