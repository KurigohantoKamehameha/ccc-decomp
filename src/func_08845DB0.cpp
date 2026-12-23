#include "game/battle_skills.h"

extern "C" {
#include "game/battle.h"

struct Action {
    int f0, type, kind, item, skill;
    int data[12];
};

struct ActionUnit {
    char pad00[0x1128];
    void *script;
    int *actions, *skills, *items;
    char pad1138[0x12A4 - 0x1138];
    Action action;
    int pending;
};

void func_08841760(SkillUnit *, int);
int func_08804E48(unsigned, int);
void Script_PrepareSubAt(void *, int, int);
int func_08804890(int, int, int);
void func_08857ABC(int, const char *, int);
void func_08849554(BattleUnit *, int, int);
int strcmp(const char *, const char *);

void func_08845DB0(ActionUnit *unit, Action action)
{
    if (action.type == -1) return;
    if (action.type == 0 && (action.kind == -1 || action.item == -1)) return;
    if (action.type == 1 && action.skill == -1) return;
    unit->action = action;
    switch (action.type) {
    case 0: {
        func_08841760((SkillUnit *)unit, 33);
        int kind = action.kind;
        int item = action.item;
        int index = func_08804E48(kind, item);
        if (index != -1) Script_PrepareSubAt(unit->script, 0, unit->items[index]);
        func_08804890(kind, item, -1);
        char *entry = (char *)Item_Find(kind, item);
        if (entry) {
            Battle *battle = Battle_Get();
            if (battle) func_08857ABC(battle->f3E0, entry + 8, 0);
        }
        break;
    }
    case 1: {
        int skill = action.skill;
        func_088419E8((SkillUnit *)unit, skill);
        int effect = SkillData_Get28(skill);
        if (effect != -1) func_08849554((BattleUnit *)unit, effect, 0);
        const char *first = (const char *)ChaData_Text0(skill);
        const char *second = ChaData_Text1(skill);
        int different = strcmp(first, second) != 0;
        Battle *battle = Battle_Get();
        if (battle) func_08857ABC(battle->f3E0, ChaData_Text1(skill), different);
        break;
    }
    }
    unit->pending = 2;
}
}
