#include "game/skill_set.h"
#include "game/chara_param_funcs.h"
#include "game/servant_skill_funcs.h"

void ServantSkill_List(int *output, unsigned char mode)
{
    int *skills = output;
    unsigned char variant = mode;
    if (UsesSkillSet(g_Save.servantId)) {
        int set = CharaParam_FindIndex(g_Save.servantId);

        for (int i = 0; i < 10; ++i) {
            *skills = ServantSkill_Get(g_Save.servantId, set, 0, i, variant);
            ++skills;
        }
        for (int i = 0; i < 6; ++i) {
            *skills = ServantSkill_Get(g_Save.servantId, set, 1, i, variant);
            ++skills;
        }
        *skills = ServantSkill_Get(g_Save.servantId, set, 5, 0, variant);
    }
}
