#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/battle_hud.h"
struct P { int a, b, c, d, e, f, g, h; };
struct BattleUnitView : BattleUnit {
    void Inc() { int v = ++hitCount; int r = 0; bool n = v < r; if (!n) { r = 99; if (!(r < v)) r = v; } hitCount = r; }
};
struct BattleHudView : BattleHud { void Set1(int i, int v) { logSlots[i].a = v; logSlots[i].b = -1; logSlots[i].c = 0; logSlots[i].d = 0; logSlots[i].e = 0; }     void Set2(int i, int v, int u) { logSlots[i].a = v; logSlots[i].b = u; logSlots[i].c = 0; logSlots[i].d = 1; }     void Set3(int i) { logSlots[i].b = -1; logSlots[i].c = 0; logSlots[i].d = 2; }     void Set5(int i, int v) { if (logSlots[i].e == 0) { logSlots[i].a = v; logSlots[i].b = -1; logSlots[i].c = 0; logSlots[i].d = 0; logSlots[i].e = 1; } } };
struct T { int a, b, c; };
struct Q { int f0[52]; int fD0; int rest[14]; };
struct Ar { int v[2]; int At(int i) const { return v[i]; } };

extern "C" {   int BattleUnit_TakeHit(BattleUnitView *); int BattleUnit_ApplyHit(BattleUnitView *, P, bool); void BattleUnit_CreateEffect(BattleUnitView *, int, int, int, int, int); void List_ClearNoFail_0899EFF8(int *); void BattleHud_SetLog(BattleHudView *, int, int);
void BattleUnit_StartAction(BattleUnitView *, int); void BattleUnit_UpdateScript(BattleUnitView *); int BattleCmd_GetHitKind(int); void BattleUnit_PrepareHit(BattleUnitView *, bool, bool, int, int); }
inline bool Has(int f, int m) { return (f & m) != 0; }
extern "C" void Battle_UpdateHits(Battle *battle)
{
    int id[2];
    unsigned char b[2];
    b[0] = 0;
    b[1] = 0;
    for (int i = 0; i < 2; i++)
    {
        int o = i == 0;
        id[i] = -1;
        BattleUnitView *u = (BattleUnitView *)battle->units.At(i);
        BattleUnitView *t = (BattleUnitView *)u->foe;
        if (u)
        {
            if (BattleUnit_TakeHit(u))
            {
                bool m = false;
                if ((*(Ar *)battle->actions).At(battle->actionIdx) == 7 || (*(Ar *)battle->actions).At(battle->actionIdx) == 8)
                    m = true;
                else
                    if (battle->stateFlags & 2)
                    {
                        if (!(battle->unitFlags[i] & 8))
                        {
                            P p = (*(P *)&u->hitDamage);
                            id[i] = BattleUnit_ApplyHit(t, p, Has(battle->unitFlags[i], 0x10));
                            b[i] = 1;
                        }
                        else
                            if (i == 0)
                            {
                                BattleUnit_CreateEffect(u, 0x1008000, 8, 0x60, 0, 0);
                                List_ClearNoFail_0899EFF8(&u->pendingEntries);
                                List_ClearNoFail_0899EFF8(&t->pendingEntries);
                                battle->unitFlags[0] |= 0x40; battle->unitFlags[1] |= 0x40; battle->helpKinds[1] = 2; battle->helpKinds[0] = 2;
                            }
                    }
                    else
                    {
                        P p = (*(P *)&u->hitDamage);
                        id[i] = BattleUnit_ApplyHit(t, p, Has(battle->unitFlags[i], 0x10));
                        P x, y;
                        P *px = &x, *py = &y;
                        b[i] = 1;
                    }
                if (Has(u->condFlags, 0x80) && !m)
                {
                    id[i] = -1;
                    List_ClearNoFail_0899EFF8(&u->pendingEntries);
                    b[i] = 0;
                }
                if ((battle->unitFlags[i] & 8) && !m)
                {
                    battle->endFlags |= 1;
                    battle->endDelay = g_Battle->camera->evenView.endDelay;
                }
                else if ((battle->unitFlags[i] & 0x10) && !m)
                {
                    battle->endFlags |= 2;
                    battle->endDelay = g_Battle->camera->finishView.endDelay;
                }
                if (!m)
                {
                    if (!(battle->unitFlags[i] & 8) && !(battle->unitFlags[i] & 0x10)) { u->Inc(); t->hitCount = 0; t->damageTotal = 0; t->hitFlags = 0;  } else { if (u->hitCount == 0) u->hitCount = 1; }
                }
                if (battle->logRequests[i].kind != 0 && !(battle->unitFlags[o] & 0x20))
                {
                    BattleHud_SetLog(((BattleHudView *)battle->hud), i, 0);
                    if (battle->logRequests[i].kind == 1)
                    {
                        ((BattleHudView *)battle->hud)->Set1(i, battle->logRequests[i].chain);
                    }
                    else
                        if (battle->logRequests[i].kind == 2)
                        {
                            ((BattleHudView *)battle->hud)->Set2(i, battle->logRequests[i].chain, battle->logRequests[i].chainIndex);
                        }
                        else
                            if (battle->logRequests[i].kind == 3)
                            {
                                ((BattleHudView *)battle->hud)->Set3(i);
                            }
                    if (battle->logRequests[o].kind == 3)
                    {
                        ((BattleHudView *)battle->hud)->Set3(o);
                        battle->logRequests[o].kind = 0;
                    }
                    battle->logRequests[i].kind = 0;
                }
                else
                    if (battle->stateFlags & 0x84)
                    {
                        if (battle->logRequests[i].kind == 0)
                        {
                            BattleHud_SetLog(((BattleHudView *)battle->hud), i, 1);
                            ((BattleHudView *)battle->hud)->Set5(i, battle->logRequests[i].chain);
                        }
                        battle->logRequests[i].kind = 0;
                    }
            }
        }
    }
    for (int i = 0; i < 2; i++)
    {
        BattleUnitView *u = (BattleUnitView *)battle->units.At(i);
        BattleUnitView *t = (BattleUnitView *)u->foe;
        if (u)
        {
            if (b[i])
            {
                if (id[i] != -1) { BattleUnit_StartAction(t, id[i]); BattleUnit_UpdateScript(t); }
                bool x = Has(battle->unitFlags[i], 0x10), y = Has(u->condFlags, 0x80);
                int z = BattleCmd_GetHitKind(battle->side[i].cmd[battle->actionIdx]);
                BattleUnit_PrepareHit(u, x, y, z, battle->side[i].chainCount);
            }
        }
    }
}
