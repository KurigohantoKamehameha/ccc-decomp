#include "game/item_menu.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B74FC;

extern "C" StateOf<ItemMenuParams> *ItemMenuState_Ctor(StateOf<ItemMenuParams> *s)
{
    s->state.current = D_089B74FC;
    s->state.previous = D_089B74FC;
    s->state.phase = 0;
    s->params.itemScroll = 0;
    s->params.itemRow = 0;
    s->params.equipScroll = 0;
    s->params.equipRow = 0;
    s->params.f10 = -1;
    s->params.f14 = -1;
    s->params.started = 0;
    return s;
}
