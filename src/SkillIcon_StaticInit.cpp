#include "game/skill_icon_funcs.h"

extern "C" {
extern int g_SkillIconText;

void SkillIcon_StaticInit(void)
{
    int *new_var;
    new_var = (int *)(((signed char *)(&g_SkillIconText)) + 0);
    *((int *)(((signed char *)(&g_SkillIconText)) + 0)) = 0;
    *((int *)(((signed char *)(&g_SkillIconText)) + 4)) = 0;
}
}
