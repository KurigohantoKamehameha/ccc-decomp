#include "game/progress.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc Progress_NoState_method;

extern "C" StateOf<ProgressParams> *ProgressState_Ctor(StateOf<ProgressParams> *s)
{
    s->state.current = Progress_NoState_method;
    s->state.previous = Progress_NoState_method;
    s->state.phase = 0;
    s->params.finished = 0;
    return s;
}
