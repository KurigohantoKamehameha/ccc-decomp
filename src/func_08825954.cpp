#include "game/skill_set.h"

extern "C" int func_08825954(int requested, unsigned char variant)
{
    int result = -1;
    int character = g_Save.f24;
    if (UsesSkillSet(character)) {
        int set = func_08823EF8(character);
        unsigned int count = 0;
        for (int i = 0; i < 10; ++i) {
            int skill = func_0882546C(g_Save.f24, set, 0, i, variant);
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
                int skill = func_0882546C(g_Save.f24, set, 1, i, variant);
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
            int skill = func_0882546C(g_Save.f24, set, 5, 0, variant);
            if (skill != -1 && requested == count) result = skill;
        }
    }
    return result;
}
