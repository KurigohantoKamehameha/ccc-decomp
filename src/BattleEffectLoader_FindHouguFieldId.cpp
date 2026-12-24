#include "game/battle.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_funcs.h"

extern "C" {
typedef struct Slots {
    char p[8];
    int id[4];
} Slots;

short BattleEffectLoader_FindHouguFieldId(int unused, int slot)
{
    Battle *b = Battle_Get();
    Slots *s;
    int i;
    if (b) {
        int *p;
        s = ((Slots *)&b->battleId);
        i = 0;
        p = s->id;
        for (; i < 4; i++, p++) {
            int id = *p;
            if (id != -1 && i == slot) {
                if (id == 0x11)
                    return 0xAA;
                if (id == 0x12)
                    return 0xAB;
                if (id == 0x13)
                    return 0xAC;
                if (id == 0x14)
                    return 0xAD;
                if (id == 0x21)
                    return 0xAE;
                if (id == 0x2D)
                    return 0xAF;
            }
        }
    }
    return -1;
}
}
