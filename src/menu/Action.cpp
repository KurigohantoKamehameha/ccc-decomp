#include "game/action_funcs.h"
#include "game/damage_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/recovery.h"
#include "game/recovery_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"

typedef struct Source {
    int type;
    int category;
    int item;
    int skill;
} Source;

extern "C" {
void Action_GetTargets(Source source, int *first, int *second)
{
    switch (source.type) {
    case 0: {
        if (source.category == -1 || source.item == -1)
            break;
        ItemParam *values = (ItemParam *)Item_Find(source.category, source.item);
        if (values) {
            *first = values->targetKind;
            *second = values->target;
        }
        break;
    }
    case 1: {
        int skill = source.skill;
        if (skill != -1) {
            *first = SkillData_Get0A(skill);
            *second = SkillData_Get0C(skill);
        }
        break;
    }
    }
}
}

typedef struct ActionData {
    unsigned char preview;
    char pad01[3];
    int kind, category, item, skill;
    int hp, mp, reduction;
    unsigned char recovery;
    char pad21[3];
    int effects[6];
} ActionData;

struct Damage {
    unsigned char preview;
    char pad01[0x13];
    int hp, mp, reduction;
    char pad20[0x1C];
    float resistance;
    int defense;
};

typedef union Action {
    ActionData data;
    Recovery recovery;
    struct Damage damage;
} Action;

int Action_Apply(Actor *source, Actor *target, Actor *action, int *mode)
{
    int ready = 0;
    int value = -1;
    switch (((Action *)action)->data.kind) {
    case 0: {
        ItemParam *item;
        if (((Action *)action)->data.category == -1 || ((Action *)action)->data.item == -1)
            break;
        item = (ItemParam *)Item_Find(((Action *)action)->data.category, ((Action *)action)->data.item);
        if (!item || item->effectOp == -1)
            break;
        *mode = item->effectOp;
        value = item->value;
        ((Action *)action)->data.effects[0] = item->effect1;
        ((Action *)action)->data.effects[1] = item->effect2;
        ((Action *)action)->data.effects[2] = 0;
        ((Action *)action)->data.effects[3] = 0;
        ((Action *)action)->data.effects[4] = 0;
        ((Action *)action)->data.effects[5] = 0;
        ready = 1;
        break;
    }
    case 1:
        if (((Action *)action)->data.skill == -1)
            break;
        *mode = SkillData_Get0E(((Action *)action)->data.skill);
        value = SkillData_Get10(((Action *)action)->data.skill);
        ((Action *)action)->data.effects[0] = SkillData_Get12(((Action *)action)->data.skill);
        ((Action *)action)->data.effects[1] = SkillData_Get14(((Action *)action)->data.skill);
        ((Action *)action)->data.effects[2] = SkillData_Get1E(((Action *)action)->data.skill);
        ((Action *)action)->data.effects[3] = SkillData_Get20(((Action *)action)->data.skill);
        ((Action *)action)->data.effects[4] = SkillData_Get22(((Action *)action)->data.skill);
        ((Action *)action)->data.effects[5] = SkillData_Get24(((Action *)action)->data.skill);
        ready = 1;
        break;
    }
    int result = 0;
    if (ready && *mode != -1 && value != -1) {
        switch (*mode) {
        case 13:
        case 14:
        case 34: {
            unsigned char drain = *mode == 34;
            result = Damage_CalcItem((void *)*mode, value, source, target, &((Action *)action)->damage, drain);
            break;
        }
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
            ((Action *)action)->data.recovery = 1;
            if (!((Action *)action)->data.kind) {
                Recovery_ApplyExact(target, &((Action *)action)->recovery, *mode, value);
            } else {
                int cost = Skill_GetMpCost(((Action *)action)->data.skill, source, 1);
                Recovery_Apply(source, target, &((Action *)action)->recovery, *mode, value, cost);
            }
            break;
        }
    }
    return result;
}
