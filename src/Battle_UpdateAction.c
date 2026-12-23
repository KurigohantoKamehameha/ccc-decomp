#include "game/battle.h"

extern void func_088390BC(Battle *);
extern int func_0883ABC0(Battle *);
extern int func_08837ED8(Battle *);
extern int func_088380C8(Battle *);
extern int func_0883B864(Battle *);
extern int Battle_UpdateRevive(Battle *);
extern int func_08838CCC(Battle *);
extern int func_0883901C(Battle *);
extern void func_0884DF74(Battle *);

int Battle_UpdateAction(Battle *battle)
{
    int result = 0;
    battle->fDC = 5;
    if (battle->f32C & 1) {
        func_088390BC(battle);
    } else if (battle->f32C & 2) {
        result = func_0883ABC0(battle);
    } else if ((battle->f32C & 4) || (battle->f32C & 0x80)) {
        result = func_08837ED8(battle);
    } else if (battle->f32C & 8) {
        result = func_088380C8(battle);
    } else if (battle->f32C & 0x10) {
        battle->f32C &= ~0x10;
        result = func_0883B864(battle);
    } else if (battle->f32C & 0x20) {
        result = Battle_UpdateRevive(battle);
    } else if (battle->f32C & 0x40) {
        result = func_08838CCC(battle);
    } else if (battle->f32C & 0x100) {
        result = func_0883901C(battle);
    }
    if (battle->fF0) func_0884DF74(battle);
    return result;
}
