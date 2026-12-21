extern "C" {
#include "game/battle.h"
int func_0883A75C(Battle *, int, int);
int func_088373B0(int);
void func_0884F5B0(Battle *, int, int, int);
void func_08837B8C(Battle *battle)
{
    unsigned char ok[2];
    for (int i = 0; i < 2; i++) {
        ok[i] = 0;
        battle->side[i].fC0 = 1;
        if (!(battle->f330[i] & 1) && !(battle->f330[i] & 2) && !(battle->f330[i] & 0x80) && !(battle->f330[i] & 0x200) && !(battle->f330[i] & 0x400))
            ok[i] = func_0883A75C(battle, i, 1);
    }
    for (int i = 0; i < 2; i++) {
        if (ok[i])
            func_0884F5B0(battle, i, func_088373B0(battle->side[i].cmd[battle->actionIdx]), battle->side[i].fD4);
    }
    battle->f384 = 0;
    battle->f359 = 1;
}
}
