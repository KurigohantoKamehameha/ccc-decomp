#include "game/item_param.h"
#include "game/item_funcs.h"
#include "game/skill_data_funcs.h"

extern "C" {
typedef struct Source
{
    int type;
    int category;
    int item;
    int skill;
} Source;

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
