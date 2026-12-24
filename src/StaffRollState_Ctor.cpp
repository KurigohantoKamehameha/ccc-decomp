#include "game/staff_roll.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089BABB0;

extern "C" StateOf<StaffRollParams> *StaffRollState_Ctor(StateOf<StaffRollParams> *s)
{
    s->state.current = D_089BABB0;
    s->state.previous = D_089BABB0;
    s->state.phase = 0;
    s->params.f0 = 1;
    s->params.finished = 0;
    return s;
}
