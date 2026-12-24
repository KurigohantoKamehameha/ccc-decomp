#include "game/info_matrix.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B6A24;

extern "C" StateOf<InfoMatrixParams> *InfoMatrixState_Ctor(StateOf<InfoMatrixParams> *s)
{
    s->state.current = D_089B6A24;
    s->state.previous = D_089B6A24;
    s->state.phase = 0;
    s->params.chara = 0;
    s->params.scroll = 0;
    s->params.slot = 0;
    s->params.finished = 0;
    s->params.fD = 0;
    return s;
}
