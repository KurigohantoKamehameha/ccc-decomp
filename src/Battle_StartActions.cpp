extern "C" {
#include "game/battle.h"
int Battle_StartUnitAction(Battle *, int, int);
int BattleCmd_GetHitKind(int);
void Battle_PrepareUnitHit(Battle *, int, int, int);

void Battle_StartActions(Battle *battle)
{
    unsigned char ok[2];
    for (int i = 0; i < 2; i++) {
        ok[i] = 0;
        battle->side[i].acting = 1;
        if (!(battle->unitFlags[i] & 1) && !(battle->unitFlags[i] & 2) && !(battle->unitFlags[i] & 0x80) &&
            !(battle->unitFlags[i] & 0x200) && !(battle->unitFlags[i] & 0x400))
            ok[i] = Battle_StartUnitAction(battle, i, 1);
    }
    for (int i = 0; i < 2; i++) {
        if (ok[i])
            Battle_PrepareUnitHit(
                battle, i, BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]), battle->side[i].chainPos);
    }
    battle->winFlags = 0;
    battle->betweenActions = 1;
}
}
