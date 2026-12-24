#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_hud.h"
extern "C" {


struct BattleHudView : BattleHud { void Set(int i, int v) { f898[i].a = v; f898[i].b = -1; f898[i].c = 0; f898[i].d = 2; } };
extern void *g_Sound;
int Battle_SetUnitAction(Battle *, int, int, bool, bool, int);
void Battle_PrepareUnitHit(Battle *, int, int, int);
void BattleHud_ShowExtraAttack(BattleHudView *);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void Battle_PlayExtraAttackTalk(int, int, BattleUnit *, int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
void Battle_StartExtraAttack(Battle *b)
{
    BattleUnit *unit = At(b->units, b->f378);
    unit->f124C = 0;
    unit->f1250 = 0;
    unit->f1254 = 0;
    int f4 = ((int)unit->f4);
    int n = ++b->side[b->f378].fD8;
    if (n == 1) {
        b->f32C |= 4;
        if (Battle_SetUnitAction(b, b->f378, 0x12, 1, 1, 0))
            Battle_PrepareUnitHit(b, b->f378, 0, 0);
    } else if (n == 2) {
        b->f32C |= 0x80;
        if (Battle_SetUnitAction(b, b->f378, 0x13, 1, 1, 0))
            Battle_PrepareUnitHit(b, b->f378, 0, 0);
    }
    BattleHud_ShowExtraAttack(((BattleHudView *)b->hud));
    int z = 0;
    Sound_PlaySeIndex(g_Sound, 0x22, z, 0, 0x7F, 0x40);
    BattleHudView *h = ((BattleHudView *)b->hud);
    h->f88C = 7;
    h->f890 = 0;
    h->f894 = 0;
    if (b->f378 == 0) {
        ((BattleHudView *)b->hud)->Set(b->f378, (b->side[b->f378].fD0 - 1) % 6 + 1);
    }
    Battle_PlayExtraAttackTalk(n, b->f378, unit, f4);
}
}
