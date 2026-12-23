#include "game/actor.h"

extern int Chara_GetKind(Actor *);
extern int func_0882546C(int, int, int, int, unsigned char);
extern int func_08825358(int, void *, unsigned char);

int func_088282AC(Actor *actor, int index, unsigned char skipCheck, unsigned char variant)
{
    int skill = -1;
    if (actor->f1B94 && index < 10) {
        switch (Chara_GetKind(actor)) {
        case 1: {
            int set = actor->charaId;
            const short *table = actor->f1B94;
            if (set >= 0x28 && set < 0x42) {
                skill = func_0882546C(actor->id, set, 0, index, variant);
            } else {
                skill = table[index + 11];
            }
            break;
        }
        case 2:
            skill = actor->f1B94[index + 11];
            break;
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
