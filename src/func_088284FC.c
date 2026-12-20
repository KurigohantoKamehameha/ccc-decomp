#include "game/actor.h"


extern int Chara_GetKind(Actor *);
extern int func_0882546C(int, int, int, int, unsigned char);
extern int func_08825358(int, void *, unsigned char);

int func_088284FC(Actor *actor, unsigned char skipCheck, unsigned char variant)
{
    int skill = -1;
    if (actor->f1B94) {
        switch (Chara_GetKind(actor)) {
        case 1: {

            const short *table = actor->f1B94;
            int set = actor->f1B90;

            if (set >= 0x28 && set < 0x42) {
                skill = func_0882546C(actor->f14, set, 5, 0, variant);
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
