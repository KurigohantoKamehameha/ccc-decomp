#include "game/skill_icon_funcs.h"
#include "game/skill_icon_globals.h"

extern "C" {

void SkillIcon_StaticInit(void)
{
    int *new_var;
    new_var = (int *)(((signed char *)(&g_SkillIconText)) + 0);
    *((int *)(((signed char *)(&g_SkillIconText)) + 0)) = 0;
    *((int *)(((signed char *)(&g_SkillIconText)) + 4)) = 0;
}
}
