#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/use_scope_funcs.h"

int Skill_IsInScope(int p0, int p1)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 530) == 0) {
        return 0;
    }
    int r0 = SkillData_Get16(p0);
    int r1 = UseScope_Matches(p1, r0);
    return r1;
}
