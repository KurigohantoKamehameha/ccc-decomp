extern "C" {
#include "game/actor.h"

int Chara_GetKind(Actor *);
void Master_GetEquipMpEffects(Actor *, int *, int *, int);

int Master_ScaleMpCost(int value, Actor *actor)
{
    if (Chara_GetKind(actor) == 0) {
        int first = 0;
        int second = 0;
        Master_GetEquipMpEffects(actor, &first, &second, 0);
        if (!first) {
            if (!second)
                return value;
        }
        if (first == 2 || second == 2) {
            value = 1;
        } else if (first == 1 || second == 1) {
            value = (int)(value * 0.5f);
        } else if (first == 4 || second == 4) {
            value = (int)(value * 2.0f);
        }
    }
    return value;
}
}
