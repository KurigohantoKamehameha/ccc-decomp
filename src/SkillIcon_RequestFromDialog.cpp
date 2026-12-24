#include "game/skill_icon.h"
#include "game/skill_icon_funcs.h"

void SkillIcon_RequestFromDialog(SkillIcon *icon)
{
    icon->flags |= 4;
}
