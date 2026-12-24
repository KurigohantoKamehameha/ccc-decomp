#include "game/battle_skills.h"

extern "C" {
#include "game/battle.h"
#include "game/battle_hud_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/script_funcs.h"
#include "game/libc_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_funcs.h"
#include "game/inventory_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/item_funcs.h"

struct BattleActionRequest {
    int f0, type, kind, item, skill;
    int data[12];
};

void BattleUnit_StartSupport(BattleUnit *unit, BattleActionRequest action)
{
    if (action.type == -1)
        return;
    if (action.type == 0 && (action.kind == -1 || action.item == -1))
        return;
    if (action.type == 1 && action.skill == -1)
        return;
    *(BattleActionRequest *)&unit->supportPreview = action;
    switch (action.type) {
    case 0: {
        BattleUnit_StartAction(unit, 33);
        int kind = action.kind;
        int item = action.item;
        int index = Item_GetScriptIndex(kind, item);
        if (index != -1)
            Script_PrepareSubAt((Script *)unit->script, 0, unit->items[index]);
        Inventory_Add(kind, item, -1);
        char *entry = (char *)Item_Find(kind, item);
        if (entry) {
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_SetHelpText(battle->hud, (int)(entry + 8), 0);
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
            BattleHud_SetHelpText(battle->hud, (int)ChaData_Text1(skill), (void *)different);
        break;
    }
    }
    unit->pending = 2;
}
}
