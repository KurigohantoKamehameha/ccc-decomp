#include "game/action_funcs.h"
#include "game/damage_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/recovery.h"
#include "game/recovery_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"

void Action_GetTargets(ActionSource source, int *targetKind, int *target)
{
    switch (source.kind) {
    case ACTION_SOURCE_ITEM: {
        if (source.category == -1 || source.item == -1)
            break;
        ItemParam *item = (ItemParam *)Item_Find(source.category, source.item);
        if (item) {
            *targetKind = item->targetKind;
            *target = item->target;
        }
        break;
    }
    case ACTION_SOURCE_SKILL: {
        int skill = source.skill;
        if (skill != -1) {
            *targetKind = SkillData_Get0A(skill);
            *target = SkillData_Get0C(skill);
        }
        break;
    }
    }
}

unsigned char Action_Apply(Actor *source, Actor *target, Action *action, int *mode)
{
    int ready = 0;
    int value = -1;
    switch (action->source.kind) {
    case ACTION_SOURCE_ITEM: {
        ItemParam *item;
        if (action->source.category == -1 || action->source.item == -1)
            break;
        item = (ItemParam *)Item_Find(action->source.category, action->source.item);
        if (!item || item->effectOp == -1)
            break;
        *mode = item->effectOp;
        value = item->value;
        action->effects[0] = item->effect1;
        action->effects[1] = item->effect2;
        action->effects[2] = 0;
        action->effects[3] = 0;
        action->effects[4] = 0;
        action->effects[5] = 0;
        ready = 1;
        break;
    }
    case ACTION_SOURCE_SKILL:
        if (action->source.skill == -1)
            break;
        *mode = SkillData_Get0E(action->source.skill);
        value = SkillData_Get10(action->source.skill);
        action->effects[0] = SkillData_Get12(action->source.skill);
        action->effects[1] = SkillData_Get14(action->source.skill);
        action->effects[2] = SkillData_Get1E(action->source.skill);
        action->effects[3] = SkillData_Get20(action->source.skill);
        action->effects[4] = SkillData_Get22(action->source.skill);
        action->effects[5] = SkillData_Get24(action->source.skill);
        ready = 1;
        break;
    }
    unsigned char result = 0;
    if (ready && *mode != -1 && value != -1) {
        switch (*mode) {
        case 13:
        case 14:
        case 34: {
            unsigned char drain = *mode == 34;
            result = Damage_CalcItem((void *)*mode, value, source, target, action, drain);
            break;
        }
        case RECOVERY_HP:
        case RECOVERY_HP_PERCENT:
        case RECOVERY_MP:
        case RECOVERY_MP_PERCENT:
        case RECOVERY_BOTH:
        case RECOVERY_BOTH_PERCENT:
        case RECOVERY_HP_PERCENT_2:
        case RECOVERY_BOTH_PERCENT_2:
            action->recovery = 1;
            if (!action->source.kind) {
                Recovery_ApplyExact(target, action, *mode, value);
            } else {
                int cost = Skill_GetMpCost(action->source.skill, source, 1);
                Recovery_Apply(source, target, action, *mode, value, cost);
            }
            break;
        }
    }
    return result;
}
