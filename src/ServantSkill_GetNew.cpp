#include "game/skill_set.h"
#include "game/chara_param_funcs.h"
#include "game/servant_skill_funcs.h"

struct SkillEntry {
    short id, requirement, first, second, third;
};

struct SkillTable {
    SkillEntry primary[10];
    SkillEntry secondary[6];
    int reserved;
    short special;
};

extern "C" SkillTable *g_ServantSkillTables[26];

int ServantSkill_GetNew(void)
{
    int result = -1;
    if (UsesSkillSet(g_Save.servantId)) {
        int set = CharaParam_FindIndex(g_Save.servantId) - 40;
        int servant = g_Save.servantLevel;
        if (set >= 26)
            return -1;
        int i = 0;
        int offset = 0;
        for (; i < 10; ++i, ++offset) {
            SkillEntry entry = g_ServantSkillTables[set]->primary[offset];
            if (entry.id != -1 && entry.requirement == servant)
                result = entry.id;
            if (result != -1)
                break;
        }
        if (result == -1) {
            for (int i = 0; i < 6; ++i) {
                SkillEntry entry = g_ServantSkillTables[set]->secondary[i];
                if (entry.id != -1 && entry.requirement == servant)
                    result = entry.id;
                if (result != -1)
                    break;
            }
        }
    }
    return result;
}
