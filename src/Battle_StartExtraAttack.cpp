#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_hud.h"
extern "C" {

struct BattleHudView : BattleHud {
    void Set(int i, int v)
    {
        logSlots[i].a = v;
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }
};

extern void *g_Sound;
int Battle_SetUnitAction(Battle *, int, int, bool, bool, int);
void Battle_PrepareUnitHit(Battle *, int, int, int);
void BattleHud_ShowExtraAttack(BattleHudView *);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void Battle_PlayExtraAttackTalk(int, int, BattleUnit *, int);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_StartExtraAttack(Battle *battle)
{
    BattleUnit *unit = At(battle->units, battle->extraAttacker);
    unit->hitCount = 0;
    unit->damageTotal = 0;
    unit->hitFlags = 0;
    int f4 = ((int)unit->foe);
    int n = ++battle->side[battle->extraAttacker].extraAttackCount;
    if (n == 1) {
        battle->stateFlags |= 4;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x12, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    } else if (n == 2) {
        battle->stateFlags |= 0x80;
        if (Battle_SetUnitAction(battle, battle->extraAttacker, 0x13, 1, 1, 0))
            Battle_PrepareUnitHit(battle, battle->extraAttacker, 0, 0);
    }
    BattleHud_ShowExtraAttack(((BattleHudView *)battle->hud));
    int z = 0;
    Sound_PlaySeIndex(g_Sound, 0x22, z, 0, 0x7F, 0x40);
    BattleHudView *h = ((BattleHudView *)battle->hud);
    h->logLevel = 7;
    h->logFrame = 0;
    h->logId = 0;
    if (battle->extraAttacker == 0) {
        ((BattleHudView *)battle->hud)
            ->Set(battle->extraAttacker, (battle->side[battle->extraAttacker].chainCount - 1) % 6 + 1);
    }
    Battle_PlayExtraAttackTalk(n, battle->extraAttacker, unit, f4);
}
}
