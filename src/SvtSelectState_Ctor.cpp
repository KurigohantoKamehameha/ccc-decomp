#include "game/svt_select.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089BA37C;

extern "C" StateOf<SvtSelectParams> *SvtSelectState_Ctor(StateOf<SvtSelectParams> *s)
{
    s->state.current = D_089BA37C;
    s->state.previous = D_089BA37C;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.finished = 0;
    return s;
}
