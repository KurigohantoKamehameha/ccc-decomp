#include "game/advice.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B2C40;

extern "C" StateOf<AdviceParams> *AdviceState_Ctor(StateOf<AdviceParams> *s)
{
    s->state.current = D_089B2C40;
    s->state.previous = D_089B2C40;
    s->state.phase = 0;
    s->params.finished = 0;
    return s;
}
