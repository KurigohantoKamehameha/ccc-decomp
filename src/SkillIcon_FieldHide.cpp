#include "game/skill_icon.h"
#include "game/skill_icon_funcs.h"

void SkillIcon_FieldHide(SkillIcon *icon)
{
    icon->flags |= 0x40;
}
