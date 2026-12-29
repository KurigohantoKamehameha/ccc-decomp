#include "game/staff_roll.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc StaffRoll_NoState_method;

extern "C" StateOf<StaffRollParams> *StaffRollState_Ctor(StateOf<StaffRollParams> *s)
{
    s->state.current = StaffRoll_NoState_method;
    s->state.previous = StaffRoll_NoState_method;
    s->state.phase = 0;
    s->params.f0 = 1;
    s->params.finished = 0;
    return s;
}
