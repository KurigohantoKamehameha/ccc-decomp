#include "game/skill_set.h"
#include "game/chara_param_funcs.h"
#include "game/servant_skill_funcs.h"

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
