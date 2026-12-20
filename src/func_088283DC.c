typedef struct {
    char pad00[0x14];
    int character;
    char pad18[0x1B78];
    int skillSet;
    const short *skills;
} SkillActor;

extern int Chara_GetKind(SkillActor *);
extern int func_0882546C(int, int, int, int, unsigned char);
extern int func_08825358(int, void *, unsigned char);

int func_088283DC(SkillActor *actor, int index, unsigned char mode)
{
    int skill = -1;
    if (actor->skills && index < 6) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            int set = actor->skillSet;
            const short *table = actor->skills;
            if (set >= 0x28 && set < 0x42) {
                skill = func_0882546C(actor->character, set, 1, index, mode);
            } else {
                skill = table[index + 21];
            }
            break;
        }
        case 2:
            skill = actor->skills[index + 21];
            break;
        }
    }

    if (skill != -1) {
        int selected = -1;
        if (func_08825358(skill, actor, 0)) {
            selected = skill;
        }
        skill = selected;
    }
    return skill;
}
