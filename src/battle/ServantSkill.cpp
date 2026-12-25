#include "game/chara_param_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/skill_set.h"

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

int ServantSkill_GetNth(int requested, unsigned char variant)
{
    int result = -1;
    int character = g_Save.servantId;
    if (UsesSkillSet(character)) {
        int set = CharaParam_FindIndex(character);
        unsigned int count = 0;
        for (int i = 0; i < 10; ++i) {
            int skill = ServantSkill_Get(g_Save.servantId, set, 0, i, variant);
            if (skill != -1) {
                if (requested == count) {
                    result = skill;
                    break;
                }
                ++count;
            }
        }
        if (result == -1) {
            for (int i = 0; i < 6; ++i) {
                int skill = ServantSkill_Get(g_Save.servantId, set, 1, i, variant);
                if (skill != -1) {
                    if (requested == count) {
                        result = skill;
                        break;
                    }
                    ++count;
                }
            }
        }
        if (result == -1) {
            int skill = ServantSkill_Get(g_Save.servantId, set, 5, 0, variant);
            if (skill != -1 && requested == count)
                result = skill;
        }
    }
    return result;
}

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
