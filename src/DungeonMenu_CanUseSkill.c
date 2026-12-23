#include "game/funcs.h"
typedef struct { char pad[0xF0]; int selected; } State;
extern void *Actor_FindByKind(int);
extern void *func_088286D4(void *, int, int);
extern int DungeonMenu_IsSkillBlocked(State *, void *);
extern int DungeonMenu_CanApplyEffect(State *, int, int);
int DungeonMenu_CanUseSkill(State *s, int id)
{
    void *actor = Actor_FindByKind(0);
    int selected = s->selected;
    void *skill;
    int first, second;
    if (id >= 0)
        selected = id;
    int one = 1;
    skill = func_088286D4(actor, selected, 1);
    if (DungeonMenu_IsSkillBlocked(s, skill) == one)
        return 0;
    first = SkillData_Get0E(skill);
    second = SkillData_Get0C(skill);
    return DungeonMenu_CanApplyEffect(s, first, second);
}
