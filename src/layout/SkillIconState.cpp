#include "game/mem_funcs.h"
#include "game/skill_icon.h"
#include "game/skill_icon_state_funcs.h"
#include "game/state_of.h"

extern "C" {
extern ScreenStateFunc D_089B7F94;
}

extern "C" {
extern StateOf<SkillIconParams> *SkillIconState_Ctor(StateOf<SkillIconParams> *s)
{
    s->state.current = D_089B7F94;
    s->state.previous = D_089B7F94;
    s->state.phase = 0;
    s->params.f0 = 0;
    return s;
}
}

void SkillIconState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
