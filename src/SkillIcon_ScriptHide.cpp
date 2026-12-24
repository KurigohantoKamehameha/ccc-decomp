#include "game/skill_icon.h"
#include "game/skill_icon_funcs.h"

void SkillIcon_ScriptHide(SkillIcon *icon)
{
    icon->flags = ((icon->flags & -9) | 0x10);
}
