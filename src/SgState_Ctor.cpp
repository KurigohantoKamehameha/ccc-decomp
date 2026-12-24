#include "game/sg.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B9B44;

extern "C" StateOf<SgParams> *SgState_Ctor(StateOf<SgParams> *s)
{
    s->state.current = D_089B9B44;
    s->state.previous = D_089B9B44;
    s->state.phase = 0;
    s->params.entry = 0;
    s->params.menuRow = 0;
    s->params.voiceRow = 0;
    s->params.scroll = 0;
    s->params.textPage = -1;
    s->params.started = 0;
    s->params.finished = 0;
    s->params.f16 = 0;
    s->params.imageShown = 0;
    return s;
}
