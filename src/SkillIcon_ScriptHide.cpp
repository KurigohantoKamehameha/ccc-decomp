#include "game/skill_icon.h"

extern "C" void SkillIcon_ScriptHide(SkillIcon* p0){ p0->flags = ((p0->flags & -9) | 0x10); }
