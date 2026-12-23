#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/battle_hud.h"
struct P { int a, b, c, d, e, f, g, h; };
struct BattleUnitView : BattleUnit {
    void Inc() { int v = ++f124C; int r = 0; bool n = v < r; if (!n) { r = 99; if (!(r < v)) r = v; } f124C = r; }
};
struct BattleHudView : BattleHud { void Set1(int i, int v) { f898[i].a = v; f898[i].b = -1; f898[i].c = 0; f898[i].d = 0; f898[i].e = 0; }     void Set2(int i, int v, int u) { f898[i].a = v; f898[i].b = u; f898[i].c = 0; f898[i].d = 1; }     void Set3(int i) { f898[i].b = -1; f898[i].c = 0; f898[i].d = 2; }     void Set5(int i, int v) { if (f898[i].e == 0) { f898[i].a = v; f898[i].b = -1; f898[i].c = 0; f898[i].d = 0; f898[i].e = 1; } } };
struct T { int a, b, c; };
struct Q { int f0[52]; int fD0; int rest[14]; };
struct Ar { int v[2]; int At(int i) const { return v[i]; } };

extern "C" {   int func_0886325C(BattleUnitView *); int func_088645F0(BattleUnitView *, P, bool); void func_08842C6C(BattleUnitView *, int, int, int, int, int); void List_ClearNoFail_0899EFF8(int *); void func_0885AD90(BattleHudView *, int, int);
void func_08841760(BattleUnitView *, int); void func_08840E80(BattleUnitView *); int func_088373B0(int); void func_08864F68(BattleUnitView *, bool, bool, int, int); }
inline bool Has(int f, int m) { return (f & m) != 0; }
extern "C" void func_0885368C(Battle *s)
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
        BattleUnitView *t = (BattleUnitView *)u->f4;
        if (u)
        {
            if (func_0886325C(u))
            {
                bool m = false;
                if ((*(Ar *)s->actions).At(s->actionIdx) == 7 || (*(Ar *)s->actions).At(s->actionIdx) == 8)
                    m = true;
                else
                    if (s->f32C & 2)
                    {
                        if (!(s->f330[i] & 8))
                        {
                            P p = (*(P *)&u->fEC);
                            id[i] = func_088645F0(t, p, Has(s->f330[i], 0x10));
                            b[i] = 1;
                        }
                        else
                            if (i == 0)
                            {
                                func_08842C6C(u, 0x1008000, 8, 0x60, 0, 0);
                                List_ClearNoFail_0899EFF8(&u->pendingEntries);
                                List_ClearNoFail_0899EFF8(&t->pendingEntries);
                                s->f330[0] |= 0x40; s->f330[1] |= 0x40; s->f338[1] = 2; s->f338[0] = 2;
                            }
                    }
                    else
                    {
                        P p = (*(P *)&u->fEC);
                        id[i] = func_088645F0(t, p, Has(s->f330[i], 0x10));
                        P x, y;
                        P *px = &x, *py = &y;
                        b[i] = 1;
                    }
                if (Has(u->f1140, 0x80) && !m)
                {
                    id[i] = -1;
                    List_ClearNoFail_0899EFF8(&u->pendingEntries);
                    b[i] = 0;
                }
                if ((s->f330[i] & 8) && !m)
                {
                    s->f3CC |= 1;
                    s->f3D0 = g_Battle->camera->f6E4.f44;
                }
                else if ((s->f330[i] & 0x10) && !m)
                {
                    s->f3CC |= 2;
                    s->f3D0 = g_Battle->camera->f734.f44;
                }
                if (!m)
                {
                    if (!(s->f330[i] & 8) && !(s->f330[i] & 0x10)) { u->Inc(); t->f124C = 0; t->f1250 = 0; t->f1254 = 0;  } else { if (u->f124C == 0) u->f124C = 1; }
                }
                if (s->f3E4[i].f0 != 0 && !(s->f330[o] & 0x20))
                {
                    func_0885AD90(((BattleHudView *)s->hud), i, 0);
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
                    if (s->f32C & 0x84)
                    {
                        if (s->f3E4[i].f0 == 0)
                        {
                            func_0885AD90(((BattleHudView *)s->hud), i, 1);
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
        BattleUnitView *t = (BattleUnitView *)u->f4;
        if (u)
        {
            if (b[i])
            {
                if (id[i] != -1) { func_08841760(t, id[i]); func_08840E80(t); }
                bool x = Has(s->f330[i], 0x10), y = Has(u->f1140, 0x80);
                int z = func_088373B0(s->side[i].cmd[s->actionIdx]);
                func_08864F68(u, x, y, z, s->side[i].fD0);
            }
        }
    }
}
