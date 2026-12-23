#include "game/skill_set.h"

extern "C" void ServantSkill_List(int *output, unsigned char mode)
{
    int *skills = output;
    unsigned char variant = mode;
    if (UsesSkillSet(g_Save.f24)) {
        int set = CharaParam_FindIndex(g_Save.f24);

        for (int i = 0; i < 10; ++i) {
            *skills = ServantSkill_Get(g_Save.f24, set, 0, i, variant);
            ++skills;
        }
        for (int i = 0; i < 6; ++i) {
            *skills = ServantSkill_Get(g_Save.f24, set, 1, i, variant);
            ++skills;
        }
        *skills = ServantSkill_Get(g_Save.f24, set, 5, 0, variant);
    }
}
