#include "game/addr.h"
#include "game/servant_skill.h"
#include "game/chara_param_funcs.h"
#include "game/flag_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/servant_skill_globals.h"
#include "game/skill_entry_funcs.h"
#include "game/skill_set.h"
#include "game/story_flags.h"

int ServantSkill_Get(int character, Addr set, int group, int index, unsigned char unlock)
{
    int result = -1;
    Addr row = set - 40;
    if (row >= 26)
        return -1;
    int servant = g_Save.servantLevel;
    switch (group) {
    case 0:
        if (index < 10) {
            SkillEntry entry = g_ServantSkillTables[row]->primary[index];
            result = SkillEntry_GetIfUnlocked((Item *)&entry, servant, unlock);
        }
        break;
    case 1:
        if (index < 6) {
            SkillEntry entry = g_ServantSkillTables[row]->secondary[index];
            result = SkillEntry_GetIfUnlocked((Item *)&entry, servant, unlock);
        }
        break;
    case 5: {
        int available = 1;
        if (set >= 40 && set < 46 && !Flag_Get(FLAG_SABER_SKILLS_OPEN))
            available = 0;
        else if (set >= 46 && set < 52 && !Flag_Get(FLAG_ARCHER_SKILLS_OPEN))
            available = 0;
        else if (set >= 52 && set < 58 && !Flag_Get(FLAG_CASTER_SKILLS_OPEN))
            available = 0;
        else if (set >= 58 && set < 64 && !Flag_Get(FLAG_GILGAMESH_SKILLS_OPEN))
            available = 0;
        if (unlock)
            available = 1;
        if (available)
            result = g_ServantSkillTables[row]->special;
        else
            result = -1;
        break;
    }
    }
    return result;
}

int ServantSkill_Count(unsigned char variant, unsigned char includeSpecial)
{
    int count = 0;
    int character = g_Save.servantId;
    if (UsesSkillSet(character)) {
        Addr set = CharaParam_FindIndex(character);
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
        Addr set = CharaParam_FindIndex(character);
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
        Addr set = CharaParam_FindIndex(g_Save.servantId);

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

int ServantSkill_GetNew(void)
{
    int result = -1;
    if (UsesSkillSet(g_Save.servantId)) {
        Addr set = CharaParam_FindIndex(g_Save.servantId) - 40;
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
