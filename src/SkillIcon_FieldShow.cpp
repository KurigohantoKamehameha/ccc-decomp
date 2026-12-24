#include "game/skill_icon.h"
#include "game/skill_icon_funcs.h"

void SkillIcon_FieldShow(SkillIcon *icon)
{
    icon->flags |= 0x20;
}
