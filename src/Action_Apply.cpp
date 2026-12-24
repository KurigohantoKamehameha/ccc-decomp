#include "game/recovery.h"
#include "game/funcs.h"
#include "game/item_param.h"

extern "C" {
typedef struct {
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

typedef union {
    ActionData data;
    Recovery recovery;
    struct Damage damage;
} Action;

extern int Damage_CalcItem(void *, int, Actor *, Actor *, struct Damage *, unsigned char);
extern int Skill_GetMpCost(int, Actor *, unsigned char);
extern void Recovery_ApplyExact(Actor *, Recovery *, int, int);
extern void Recovery_Apply(Actor *, Actor *, Recovery *, int, int, int);

int Action_Apply(Actor *source, Actor *target, Action *action, int *mode)
{
    int ready = 0;
    int value = -1;
    switch (action->data.kind) {
    case 0: {
        ItemParam *item;
        if (action->data.category == -1 || action->data.item == -1)
            break;
        item = (ItemParam *)Item_Find(action->data.category, action->data.item);
        if (!item || item->effectOp == -1)
            break;
        *mode = item->effectOp;
        value = item->value;
        action->data.effects[0] = item->effect1;
        action->data.effects[1] = item->effect2;
        action->data.effects[2] = 0;
        action->data.effects[3] = 0;
        action->data.effects[4] = 0;
        action->data.effects[5] = 0;
        ready = 1;
        break;
    }
    case 1:
        if (action->data.skill == -1)
            break;
        *mode = SkillData_Get0E(action->data.skill);
        value = SkillData_Get10(action->data.skill);
        action->data.effects[0] = SkillData_Get12(action->data.skill);
        action->data.effects[1] = SkillData_Get14(action->data.skill);
        action->data.effects[2] = SkillData_Get1E(action->data.skill);
        action->data.effects[3] = SkillData_Get20(action->data.skill);
        action->data.effects[4] = SkillData_Get22(action->data.skill);
        action->data.effects[5] = SkillData_Get24(action->data.skill);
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
            result = Damage_CalcItem((void *)*mode, value, source, target, &action->damage, drain);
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
            action->data.recovery = 1;
            if (!action->data.kind) {
                Recovery_ApplyExact(target, &action->recovery, *mode, value);
            } else {
                int cost = Skill_GetMpCost(action->data.skill, source, 1);
                Recovery_Apply(source, target, &action->recovery, *mode, value, cost);
            }
            break;
        }
    }
    return result;
}
}
