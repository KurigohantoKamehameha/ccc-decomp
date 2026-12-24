#include "game/dungeon_menu_funcs.h"
#include "game/skill_funcs.h"

void DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, int a)
{
    Skill_IsBlocked(a);
}
