#include "game/skill_icon.h"

extern "C" void SkillIcon_FieldHide(SkillIcon *icon)
{
    icon->flags |= 0x40;
}
