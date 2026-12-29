#include "game/advice.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc Advice_NoState_method;

extern "C" StateOf<AdviceParams> *AdviceState_Ctor(StateOf<AdviceParams> *s)
{
    s->state.current = Advice_NoState_method;
    s->state.previous = Advice_NoState_method;
    s->state.phase = 0;
    s->params.finished = 0;
    return s;
}
