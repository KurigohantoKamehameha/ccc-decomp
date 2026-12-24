#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
extern "C" {
inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline bool Has(BattleUnit **u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline int Nine(Battle *b)
{
    int r = 9;
    if ((b->flags & 8) && b->turnLimit != 1)
        r = 4;
    return r;
}

inline int Rest(Battle *b, int q, Actor *d)
{
    int r = 7;
    if (q != 0x28) {
        r = 8;
        if (q != 0x27) {
            if (d->charaId == 0x43 || d->charaId == 0x45)
                r = 9;
            else {
                r = 0;
                if (!(b->flags & 8) || b->turnLimit == 1)
                    r = 1;
            }
        }
    }
    return r;
}

inline int Rm(Battle *b, int q, Actor *d)
{
    int r;
    if (q == 0x21)
        r = 0;
    else if (q == 0x2D || q == 0x15)
        r = 10;
    else if (q == 0x18 || q == 0x20 || q == 0x22 || q == 0x23 || q == 0x25 || q == 0x2A || q == 0x2B || q == 0x2C ||
             q == 0x2E || q == 0x1F)
        r = Nine(b);
    else
        r = Rest(b, q, d);
    return r;
}

inline int Main(Battle *b, int q, Actor *d)
{
    int r;
    if (q == 0x2F)
        r = 4;
    else if (q == 0x19)
        r = 2;
    else if (q == 0x18 && d->charaId == 0x67)
        r = 4;
    else
        r = Rm(b, q, d);
    return r;
}

inline int Def(int q)
{
    int r = 2;
    if (q == 0x5C || q == 0x5D || q == 0x5E || q == 0x5F || q == 0x60)
        r = 3;
    return r;
}

inline int Both(Battle *b, int *k, Actor *d)
{
    int c = k[2];
    if ((c == 2 && k[3] == 3) || (k[3] == 2 && c == 3))
        return 6;
    if (k[0] == CHARA_GAWAIN && k[1] == CHARA_BB_MOONCANCER && c == 0xB)
        return 6;
    if (k[0] == 0x2F || k[1] == 0x2F)
        return 1;
    return Main(b, k[1], d);
}

int Battle_GetVsType(Battle *battle)
{
    int kinds[4];
    BattleUnit **us = battle->units;
    BattleUnit *u;
    int k;
    for (int i = 0; i < 4; i++) {
        k = -1;
        if (Has(us, i)) {
            u = At(us, i);
            k = u->kind;
        }
        kinds[i] = k;
    }
    BattleUnit *a = us[0];
    BattleUnit *c = us[1];
    int ka = -1;
    if (a)
        ka = Chara_GetKind(a->actor);
    Actor *d = 0;
    int kc = -1;
    if (c) {
        d = c->actor;
        kc = Chara_GetKind(d);
    }
    int r;
    if (!a)
        r = 2;
    else if (ka == 1 && kc == 1)
        r = Both(battle, kinds, d);
    else
        r = Def(kinds[1]);
    return r;
}
}
