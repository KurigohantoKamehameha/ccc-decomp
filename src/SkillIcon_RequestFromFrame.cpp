#include "game/skill_icon.h"

extern "C" void SkillIcon_RequestFromFrame(SkillIcon *icon)
{
    icon->flags |= 2;
}
