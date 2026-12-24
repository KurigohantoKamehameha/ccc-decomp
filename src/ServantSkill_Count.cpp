#include "game/skill_set.h"
#include "game/chara_param_funcs.h"
#include "game/servant_skill_funcs.h"

int ServantSkill_Count(unsigned char variant, unsigned char includeSpecial)
{
    int count = 0;
    int character = g_Save.servantId;
    if (UsesSkillSet(character)) {
        int set = CharaParam_FindIndex(character);
        for (int i = 0; i < 10; ++i)
            if (ServantSkill_Get(g_Save.servantId, set, 0, i, variant) != -1)
                ++count;
        for (int i = 0; i < 6; ++i)
            if (ServantSkill_Get(g_Save.servantId, set, 1, i, variant) != -1)
                ++count;
        if (includeSpecial && ServantSkill_Get(g_Save.servantId, set, 5, 0, variant) != -1)
            ++count;
    }
    return count;
}
