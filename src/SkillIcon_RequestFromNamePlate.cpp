#include "game/skill_icon.h"

extern "C" void SkillIcon_RequestFromNamePlate(SkillIcon *icon)
{
    icon->flags |= 1;
}
