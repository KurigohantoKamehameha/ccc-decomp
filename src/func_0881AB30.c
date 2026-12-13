typedef struct Actor Actor;
typedef struct SkillData SkillData;

extern SkillData *func_088286D4(Actor *actor, int index, int category);
extern int SkillData_Get12(SkillData *skill);
extern int SkillData_Get08(SkillData *skill);
extern int func_088270A0(Actor *actor);

int func_0881AB30(Actor *actor, int *requiredCost)
{
    int maxCost = 0;
    if (requiredCost) {
        *requiredCost = 0;
    }

    int index = 0;
    do {
        SkillData *skill = func_088286D4(actor, index, 2);
        int kind = SkillData_Get12(skill);
        if (kind >= 106 && kind < 109) {
            int cost = SkillData_Get08(skill);
            if (maxCost < cost) {
                maxCost = cost;
            }
        }
        ++index;
    } while (index < 2);

    if (requiredCost) {
        *requiredCost = maxCost;
    }
    if (func_088270A0(actor) < maxCost) {
        return 0;
    }
    return 1;
}
