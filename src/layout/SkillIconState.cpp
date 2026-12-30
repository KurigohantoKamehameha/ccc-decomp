#include "game/mem_funcs.h"
#include "game/skill_icon.h"
#include "game/skill_icon_state_funcs.h"
#include "game/state_of.h"

extern "C" {
extern ScreenStateFunc SkillIcon_NoState_method;
}

extern "C" {
StateOf<SkillIconParams> *SkillIconState_Ctor(StateOf<SkillIconParams> *owner)
{
    owner->state.current = SkillIcon_NoState_method;
    owner->state.previous = SkillIcon_NoState_method;
    owner->state.phase = 0;
    owner->params.f0 = 0;
    return owner;
}
}

void SkillIconState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
