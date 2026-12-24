#include "game/skill_icon.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B7F94;

extern "C" StateOf<SkillIconParams> *SkillIconState_Ctor(StateOf<SkillIconParams> *s)
{
    s->state.current = D_089B7F94;
    s->state.previous = D_089B7F94;
    s->state.phase = 0;
    s->params.f0 = 0;
    return s;
}
