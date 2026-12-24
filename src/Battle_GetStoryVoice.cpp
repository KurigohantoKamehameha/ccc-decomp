#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/chara_ids.h"

struct In {
    char pad0[0x1B90];
    int charaId;
};

struct Un {
    char pad0[0x18];
    int kind;
};

struct Ut {
    In *actor;
    char pad4[0x4];
    Un *master;
    char padC[0xC];
    int kind;
};

struct Ls {
    Ut *u[4];

    Ut *At(int i) const
    {
        if (i < 0 || i >= 4)
            return 0;
        return u[i];
    }
};

int Battle_GetStoryVoice(Battle *battle)
{
    int k[2], w[2];
    int r = -1;
    int f = 1;
    for (int i = 0; i < 2; i++) {
        Ut *a = (*(Ls *)&battle->units).At(i);
        k[i] = a->kind;
        a = (*(Ls *)&battle->units).At(i);
        w[i] = a->actor->charaId;
        if (i == 0) {
            a = (*(Ls *)&battle->units).At(i);
            if (a->master) {
                a = (*(Ls *)&battle->units).At(i);
                if (a->master->kind == 1)
                    f = 0;
            }
        }
    }
    if (k[0] == CHARA_SABER) {
        if (w[1] == 0x42)
            r = 0;
        else if (w[1] == 0x44)
            r = 4;
        else if (w[1] == 0x50)
            r = 8;
        else if (w[1] == 0x4C)
            r = 12;
        else if (w[1] == 0x48)
            r = 16;
        else if (w[1] == 0x67)
            r = 20;
        else if (w[1] == 0x54)
            r = 24;
        else if (w[1] == 0x5E)
            r = 29;
        else if (w[1] == 0x62)
            r = 33;
        else if (w[1] == 0x7A)
            r = 37;
        else if (w[1] == 0x72)
            r = 41;
        else if (w[1] == 0x7D)
            r = 45;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = 51;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_ARCHER) {
        if (w[1] == 0x42)
            r = 1;
        else if (w[1] == 0x44)
            r = 5;
        else if (w[1] == 0x50)
            r = 9;
        else if (w[1] == 0x4C)
            r = 13;
        else if (w[1] == 0x48)
            r = 17;
        else if (w[1] == 0x67)
            r = 21;
        else if (w[1] == 0x54)
            r = f ? 0x19 : 0x1A;
        else if (w[1] == 0x5E)
            r = 30;
        else if (w[1] == 0x62)
            r = 34;
        else if (w[1] == 0x7A)
            r = 38;
        else if (w[1] == 0x72)
            r = 42;
        else if (w[1] == 0x7D)
            r = 46;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = f ? 0x33 : 0x34;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_CASTER) {
        if (w[1] == 0x42)
            r = 2;
        else if (w[1] == 0x44)
            r = 6;
        else if (w[1] == 0x50)
            r = 10;
        else if (w[1] == 0x4C)
            r = 14;
        else if (w[1] == 0x48)
            r = 18;
        else if (w[1] == 0x67)
            r = 22;
        else if (w[1] == 0x54)
            r = 27;
        else if (w[1] == 0x5E)
            r = 31;
        else if (w[1] == 0x62)
            r = 35;
        else if (w[1] == 0x7A)
            r = 39;
        else if (w[1] == 0x72)
            r = 43;
        else if (w[1] == 0x7D)
            r = 47;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = 51;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_GILGAMESH) {
        if (w[1] == 0x42)
            r = 3;
        else if (w[1] == 0x44)
            r = 7;
        else if (w[1] == 0x50)
            r = 11;
        else if (w[1] == 0x4C)
            r = 15;
        else if (w[1] == 0x48)
            r = 19;
        else if (w[1] == 0x67)
            r = 23;
        else if (w[1] == 0x54)
            r = 28;
        else if (w[1] == 0x5E)
            r = 32;
        else if (w[1] == 0x62)
            r = 36;
        else if (w[1] == 0x7A)
            r = 40;
        else if (w[1] == 0x72)
            r = 44;
        else if (w[1] == 0x7D)
            r = 48;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = 51;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_ELIZABETH_PARTNER) {
        if (w[1] == 0x76 || w[1] == 0x79 || w[1] == 0x7C || w[1] == 0x7F)
            r = 0x31;
    }
    return r;
}
