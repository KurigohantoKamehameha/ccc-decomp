#include "game/master_funcs.h"

extern "C" {
int Master_GetEquipSkill(Actor *actor, int n, int kind)
{
    int found[4] = {-1, -1, -1, -1};
    int seen = 0, i;
    for (i = 0; i < 4; i++) {
        found[i] = Master_GetEquipSkillAt(actor, i, kind);
        if (found[i] != -1) {
            if (n == seen)
                return found[i];
            seen++;
        }
    }
    return -1;
}
}
