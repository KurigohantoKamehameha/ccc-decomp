#include "game/flag_funcs.h"
#include "game/skill_funcs.h"
#include "game/story_flags.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_BlockedSkills;

int Skill_IsBlocked(int arg0)
{
    int *var_a0;
    unsigned int var_a1;

    if (Flag_Get(FLAG_SKILLS_BLOCKED) != 0) {
        var_a1 = 0;
        var_a0 = &g_BlockedSkills;
    loop_2:
        var_a1 += 1;
        if (arg0 != *var_a0) {
            var_a0 += 1;
            if (var_a1 >= 6U) {
                return 0;
            }
            goto loop_2;
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
