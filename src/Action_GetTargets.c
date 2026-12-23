#include "game/funcs.h"

typedef struct {
    int type;
    int category;
    int item;
    int skill;
} Source;

typedef struct {
    char pad00[0x20];
    int first;
    int second;
} ItemValues;

void Action_GetTargets(Source source, int *first, int *second)
{
    switch (source.type) {
    case 0: {
        if (source.category == -1 || source.item == -1) break;
        ItemValues *values = Item_Find(source.category, source.item);
        if (values) {
            *first = values->first;
            *second = values->second;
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
