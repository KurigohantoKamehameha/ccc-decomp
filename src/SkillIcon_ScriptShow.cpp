#include "game/skill_icon.h"

extern "C" void SkillIcon_ScriptShow(SkillIcon *icon)
{
    icon->flags |= 8;
}
