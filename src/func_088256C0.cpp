#include "game/skill_set.h"

extern "C" int func_088256C0(unsigned char variant, unsigned char includeSpecial)
{
    int count = 0;
    int character = g_Save.f24;
    if (UsesSkillSet(character)) {
        int set = func_08823EF8(character);
        for (int i = 0; i < 10; ++i)
            if (func_0882546C(g_Save.f24, set, 0, i, variant) != -1) ++count;
        for (int i = 0; i < 6; ++i)
            if (func_0882546C(g_Save.f24, set, 1, i, variant) != -1) ++count;
        if (includeSpecial && func_0882546C(g_Save.f24, set, 5, 0, variant) != -1)
            ++count;
    }
    return count;
}
