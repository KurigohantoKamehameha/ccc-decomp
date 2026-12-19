#include "game/skill_set.h"

extern "C" void func_08825AE0(int *output, unsigned char mode)
{
    int *skills = output;
    unsigned char variant = mode;
    if (UsesSkillSet(g_Save.f24)) {
        int set = func_08823EF8(g_Save.f24);

        for (int i = 0; i < 10; ++i) {
            *skills = func_0882546C(g_Save.f24, set, 0, i, variant);
            ++skills;
        }
        for (int i = 0; i < 6; ++i) {
            *skills = func_0882546C(g_Save.f24, set, 1, i, variant);
            ++skills;
        }
        *skills = func_0882546C(g_Save.f24, set, 5, 0, variant);
    }
}
