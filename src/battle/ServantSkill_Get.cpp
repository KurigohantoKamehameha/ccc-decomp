#include "game/skill_set.h"
extern "C" {
#include "game/servant_skill_funcs.h"
#include "game/flag_funcs.h"
#include "game/servant_skill_globals.h"
#include "game/story_flags.h"
}

struct SkillEntry {
    short id, requirement, first, second, third;
};

struct SkillTable {
    SkillEntry primary[10];
    SkillEntry secondary[6];
    int reserved;
    short special;
};

extern "C" int SkillEntry_GetIfUnlocked(const SkillEntry *, int, unsigned char);

int ServantSkill_Get(int character, int set, int group, int index, unsigned char unlock)
{
    int result = -1;
    int row = set - 40;
    if (row >= 26)
        return -1;
    int servant = g_Save.servantLevel;
    switch (group) {
    case 0:
        if (index < 10) {
            SkillEntry entry = g_ServantSkillTables[row]->primary[index];
            result = SkillEntry_GetIfUnlocked(&entry, servant, unlock);
        }
        break;
    case 1:
        if (index < 6) {
            SkillEntry entry = g_ServantSkillTables[row]->secondary[index];
            result = SkillEntry_GetIfUnlocked(&entry, servant, unlock);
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
