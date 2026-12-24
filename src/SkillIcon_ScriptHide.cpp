#include "game/skill_icon.h"

extern "C" void SkillIcon_ScriptHide(SkillIcon *icon)
{
    icon->flags = ((icon->flags & -9) | 0x10);
}
