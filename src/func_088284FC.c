typedef struct {
    char pad00[0x14];
    int character;
    char pad18[0x1B78];
    int skillSet;
    const short *skills;
} SkillActor;

extern int func_08826A4C(SkillActor *);
extern int func_0882546C(int, int, int, int, unsigned char);
extern int func_08825358(int, void *, unsigned char);

int func_088284FC(SkillActor *actor, unsigned char skipCheck, unsigned char variant)
{
    int skill = -1;
    if (actor->skills) {
        switch (func_08826A4C(actor)) {
        case 1: {

            const short *table = actor->skills;
            int set = actor->skillSet;

            if (set >= 0x28 && set < 0x42) {
                skill = func_0882546C(actor->character, set, 5, 0, variant);
            } else {
                skill = table[28];
            }
            break;
        }
        }
    }

    if (skill != -1 && !skipCheck) {
        int selected = -1;
        if (func_08825358(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}
