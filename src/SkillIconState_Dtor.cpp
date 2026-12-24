#include "game/mem_funcs.h"
#include "game/skill_icon_state_funcs.h"

void SkillIconState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
