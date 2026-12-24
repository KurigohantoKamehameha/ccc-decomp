#include "game/battle_skills.h"

extern "C" {
#include "game/battle.h"

struct Action {
    int f0, type, kind, item, skill;
    int data[12];
};

void BattleUnit_StartAction(BattleUnit *, int);
int Item_GetScriptIndex(unsigned, int);
void Script_PrepareSubAt(void *, int, int);
int Inventory_Add(int, int, int);
void BattleHud_SetHelpText(struct BattleHud *, const char *, int);
void BattleUnit_PlayVoice(BattleUnit *, int, int);
int strcmp(const char *, const char *);

void BattleUnit_StartSupport(BattleUnit *unit, Action action)
{
    if (action.type == -1)
        return;
    if (action.type == 0 && (action.kind == -1 || action.item == -1))
        return;
    if (action.type == 1 && action.skill == -1)
        return;
    *(Action *)&unit->supportPreview = action;
    switch (action.type) {
    case 0: {
        BattleUnit_StartAction(unit, 33);
        int kind = action.kind;
        int item = action.item;
        int index = Item_GetScriptIndex(kind, item);
        if (index != -1)
            Script_PrepareSubAt(unit->script, 0, unit->items[index]);
        Inventory_Add(kind, item, -1);
        char *entry = (char *)Item_Find(kind, item);
        if (entry) {
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_SetHelpText(battle->hud, entry + 8, 0);
        }
        break;
    }
    case 1: {
        int skill = action.skill;
        BattleUnit_RunSkillScript(unit, skill);
        int effect = SkillData_Get28(skill);
        if (effect != -1)
            BattleUnit_PlayVoice(unit, effect, 0);
        const char *first = (const char *)ChaData_Text0(skill);
        const char *second = ChaData_Text1(skill);
        int different = strcmp(first, second) != 0;
        Battle *battle = Battle_Get();
        if (battle)
            BattleHud_SetHelpText(battle->hud, ChaData_Text1(skill), different);
        break;
    }
    }
    unit->pending = 2;
}
}
