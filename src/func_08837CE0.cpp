#include "game/battle.h"
#include "game/battle_unit.h"
extern "C" {


struct Slot { int a, b, c, d, e; };
struct Hud { char p[0x88C]; int f88C, f890, f894; Slot slots[2]; void Set(int i, int v) { slots[i].a = v; slots[i].b = -1; slots[i].c = 0; slots[i].d = 2; } };

extern void *g_Sound;
int func_0884F3B0(Battle *, int, int, bool, bool, int);
void func_0884F5B0(Battle *, int, int, int);
void func_08857634(Hud *);
void Sound_PlaySeIndex(void *, int, int, int, int, int);
void func_088373F8(int, int, BattleUnit *, int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
void func_08837CE0(Battle *b)
{
    BattleUnit *unit = At(b->units, b->f378);
    unit->f124C = 0;
    unit->f1250 = 0;
    unit->f1254 = 0;
    int f4 = ((int)unit->f4);
    int n = ++b->side[b->f378].fD8;
    if (n == 1) {
        b->f32C |= 4;
        if (func_0884F3B0(b, b->f378, 0x12, 1, 1, 0))
            func_0884F5B0(b, b->f378, 0, 0);
    } else if (n == 2) {
        b->f32C |= 0x80;
        if (func_0884F3B0(b, b->f378, 0x13, 1, 1, 0))
            func_0884F5B0(b, b->f378, 0, 0);
    }
    func_08857634(((Hud *)b->hud));
    int z = 0;
    Sound_PlaySeIndex(g_Sound, 0x22, z, 0, 0x7F, 0x40);
    Hud *h = ((Hud *)b->hud);
    h->f88C = 7;
    h->f890 = 0;
    h->f894 = 0;
    if (b->f378 == 0) {
        ((Hud *)b->hud)->Set(b->f378, (b->side[b->f378].fD0 - 1) % 6 + 1);
    }
    func_088373F8(n, b->f378, unit, f4);
}
}
