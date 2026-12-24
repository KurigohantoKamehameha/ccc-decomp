#include "game/skill_icon.h"

extern "C" void SkillIcon_RequestFromDialog(SkillIcon *icon)
{
    icon->flags |= 4;
}
