#include "game/dungeon_menu_funcs.h"
#include "game/skill_funcs.h"

int DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, int a)
{
    return Skill_IsBlocked(a);
}
