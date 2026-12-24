#include "game/equip_menu.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B50FC;

extern "C" StateOf<EquipMenuParams> *EquipMenuState_Ctor(StateOf<EquipMenuParams> *s)
{
    s->state.current = D_089B50FC;
    s->state.previous = D_089B50FC;
    s->state.phase = 0;
    s->params.scroll = 0;
    s->params.row = 0;
    s->params.startScroll = -1;
    s->params.startRow = -1;
    s->params.slot = 0;
    s->params.f14 = 0;
    s->params.started = 0;
    s->params.initialized = 0;
    return s;
}
