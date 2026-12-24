#include "game/funcs.h"
#include "game/dungeon_menu.h"
#include "game/actor_funcs.h"

extern "C" {
extern void *Master_GetEquipSkill(void *, int, int);
extern int DungeonMenu_IsSkillBlocked(DungeonMenu *, void *);
extern int DungeonMenu_CanApplyEffect(DungeonMenu *, int, int);

int DungeonMenu_CanUseSkill(DungeonMenu *dungeonMenu, int id)
{
    void *actor = Actor_FindByKind(0);
    int selected = dungeonMenu->skillRow;
    void *skill;
    int first, second;
    if (id >= 0)
        selected = id;
    int one = 1;
    skill = Master_GetEquipSkill(actor, selected, 1);
    if (DungeonMenu_IsSkillBlocked(dungeonMenu, skill) == one)
        return 0;
    first = SkillData_Get0E((int)skill);
    second = SkillData_Get0C((int)skill);
    return DungeonMenu_CanApplyEffect(dungeonMenu, first, second);
}
}
