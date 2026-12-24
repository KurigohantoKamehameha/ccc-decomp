#include "game/skill_icon.h"

extern "C" void SkillIcon_FieldShow(SkillIcon *icon)
{
    icon->flags |= 0x20;
}
