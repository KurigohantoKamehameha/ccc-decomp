#include "game/unit_events.h"
#include "game/battle.h"
extern "C" {
void func_0883F5A0(Battle *, BattleUnit *);
int func_0884BE5C(int, int);
}
extern "C" void func_08865564(BattleUnit *u, int kind, int a, int b, int c, int d, int e, unsigned char f)
{
    UnitMessage m;
    UnitMessageVec z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    m.position = z;
    m.f31 = 0;
    m.frame = kind;
    m.f4 = (int)u;
    m.f8 = a;
    m.fC = b;
    m.f10 = c;
    m.f14 = e;
    m.f18 = d;
    m.f30 = f;
    if (kind <= 0) {
        *(UnitMessage *)&u->f1260 = m;
        Battle *bt = Battle_Get();
        if (bt)
            func_0883F5A0(bt, u);
    } else
        u->messages.push_back(m);
    Battle *bt = Battle_Get();
    if (bt) {
        int i;
        int *cmds = bt->actions;
        int c = bt->actionIdx[cmds];
        if (c == 9 || c == 10) {
            if (!func_0884BE5C(u->side, 0)) {
                i = u->f4->side;
                int *v = bt->f338;
                if (kind < v[i])
                    bt->f338[i] = kind;
            }
        } else if (c == 11 || c == 12) {
            if (!func_0884BE5C(u->side, 1)) {
                i = u->f4->side;
                int *v = bt->f338;
                if (kind - 0x89 < v[i])
                    bt->f338[i] = kind - 0x89;
            }
        }
    }
}
