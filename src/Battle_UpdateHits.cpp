#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/battle_hud.h"
struct P { int a, b, c, d, e, f, g, h; };
struct BattleUnitView : BattleUnit {
    void Inc() { int v = ++f124C; int r = 0; bool n = v < r; if (!n) { r = 99; if (!(r < v)) r = v; } f124C = r; }
};
struct BattleHudView : BattleHud { void Set1(int i, int v) { logSlots[i].a = v; logSlots[i].b = -1; logSlots[i].c = 0; logSlots[i].d = 0; logSlots[i].e = 0; }     void Set2(int i, int v, int u) { logSlots[i].a = v; logSlots[i].b = u; logSlots[i].c = 0; logSlots[i].d = 1; }     void Set3(int i) { logSlots[i].b = -1; logSlots[i].c = 0; logSlots[i].d = 2; }     void Set5(int i, int v) { if (logSlots[i].e == 0) { logSlots[i].a = v; logSlots[i].b = -1; logSlots[i].c = 0; logSlots[i].d = 0; logSlots[i].e = 1; } } };
struct T { int a, b, c; };
struct Q { int f0[52]; int fD0; int rest[14]; };
struct Ar { int v[2]; int At(int i) const { return v[i]; } };

extern "C" {   int BattleUnit_TakeHit(BattleUnitView *); int BattleUnit_ApplyHit(BattleUnitView *, P, bool); void BattleUnit_CreateEffect(BattleUnitView *, int, int, int, int, int); void List_ClearNoFail_0899EFF8(int *); void BattleHud_SetLog(BattleHudView *, int, int);
void BattleUnit_StartAction(BattleUnitView *, int); void BattleUnit_UpdateScript(BattleUnitView *); int BattleCmd_GetHitKind(int); void BattleUnit_PrepareHit(BattleUnitView *, bool, bool, int, int); }
inline bool Has(int f, int m) { return (f & m) != 0; }
extern "C" void Battle_UpdateHits(Battle *s)
{
    int id[2];
    unsigned char b[2];
    b[0] = 0;
    b[1] = 0;
    for (int i = 0; i < 2; i++)
    {
        int o = i == 0;
        id[i] = -1;
        BattleUnitView *u = (BattleUnitView *)s->units.At(i);
        BattleUnitView *t = (BattleUnitView *)u->foe;
        if (u)
        {
            if (BattleUnit_TakeHit(u))
            {
                bool m = false;
                if ((*(Ar *)s->actions).At(s->actionIdx) == 7 || (*(Ar *)s->actions).At(s->actionIdx) == 8)
                    m = true;
                else
                    if (s->stateFlags & 2)
                    {
                        if (!(s->unitFlags[i] & 8))
                        {
                            P p = (*(P *)&u->fEC);
                            id[i] = BattleUnit_ApplyHit(t, p, Has(s->unitFlags[i], 0x10));
                            b[i] = 1;
                        }
                        else
                            if (i == 0)
                            {
                                BattleUnit_CreateEffect(u, 0x1008000, 8, 0x60, 0, 0);
                                List_ClearNoFail_0899EFF8(&u->pendingEntries);
                                List_ClearNoFail_0899EFF8(&t->pendingEntries);
                                s->unitFlags[0] |= 0x40; s->unitFlags[1] |= 0x40; s->helpKinds[1] = 2; s->helpKinds[0] = 2;
                            }
                    }
                    else
                    {
                        P p = (*(P *)&u->fEC);
                        id[i] = BattleUnit_ApplyHit(t, p, Has(s->unitFlags[i], 0x10));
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
                if ((s->unitFlags[i] & 8) && !m)
                {
                    s->f3CC |= 1;
                    s->endDelay = g_Battle->camera->evenView.endDelay;
                }
                else if ((s->unitFlags[i] & 0x10) && !m)
                {
                    s->f3CC |= 2;
                    s->endDelay = g_Battle->camera->finishView.endDelay;
                }
                if (!m)
                {
                    if (!(s->unitFlags[i] & 8) && !(s->unitFlags[i] & 0x10)) { u->Inc(); t->f124C = 0; t->damageTotal = 0; t->hitFlags = 0;  } else { if (u->f124C == 0) u->f124C = 1; }
                }
                if (s->f3E4[i].f0 != 0 && !(s->unitFlags[o] & 0x20))
                {
                    BattleHud_SetLog(((BattleHudView *)s->hud), i, 0);
                    if (s->f3E4[i].f0 == 1)
                    {
                        ((BattleHudView *)s->hud)->Set1(i, s->f3E4[i].f4);
                    }
                    else
                        if (s->f3E4[i].f0 == 2)
                        {
                            ((BattleHudView *)s->hud)->Set2(i, s->f3E4[i].f4, s->f3E4[i].f8);
                        }
                        else
                            if (s->f3E4[i].f0 == 3)
                            {
                                ((BattleHudView *)s->hud)->Set3(i);
                            }
                    if (s->f3E4[o].f0 == 3)
                    {
                        ((BattleHudView *)s->hud)->Set3(o);
                        s->f3E4[o].f0 = 0;
                    }
                    s->f3E4[i].f0 = 0;
                }
                else
                    if (s->stateFlags & 0x84)
                    {
                        if (s->f3E4[i].f0 == 0)
                        {
                            BattleHud_SetLog(((BattleHudView *)s->hud), i, 1);
                            ((BattleHudView *)s->hud)->Set5(i, s->f3E4[i].f4);
                        }
                        s->f3E4[i].f0 = 0;
                    }
            }
        }
    }
    for (int i = 0; i < 2; i++)
    {
        BattleUnitView *u = (BattleUnitView *)s->units.At(i);
        BattleUnitView *t = (BattleUnitView *)u->foe;
        if (u)
        {
            if (b[i])
            {
                if (id[i] != -1) { BattleUnit_StartAction(t, id[i]); BattleUnit_UpdateScript(t); }
                bool x = Has(s->unitFlags[i], 0x10), y = Has(u->condFlags, 0x80);
                int z = BattleCmd_GetHitKind(s->side[i].cmd[s->actionIdx]);
                BattleUnit_PrepareHit(u, x, y, z, s->side[i].chainCount);
            }
        }
    }
}
