#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
struct BattleUnitView : BattleUnit {
    bool Has(unsigned int m) const { return (f140 & m) != 0; }
    void Fold() { int d = turnDamage; turnDamage = 0; totalDamage += d; }
};
extern "C" { int Chara_GetHp(Actor *); void *memset(void *, int, int); int rand(void); void Battle_RollExtraSkills(Battle *, int); }
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } bool Roll(int p) { return Next() % 100 <= p; } };
extern "C" void Battle_ResetCmds(Battle *b)
{
    BattleUnitArray &l = b->units;
    b->actionIdx = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            b->side[i].cmd[j] = 0;
            b->side[i].fC1[j] = 0;
            b->side[i].used[j] = 0;
            b->side[i].f36[j] = 0;
            b->side[i].fDC[j] = 0;
            b->side[i].f3C[j] = 0;
            b->side[i].f42[j] = 0;
        }
        b->side[i].fD8 = 0;
        b->side[i].fD0 = 0;
        int n = 0;
        int has = l.At(i) != 0;
        if (has) {
            BattleUnitView *u = (BattleUnitView *)l.At(i);
            n = Chara_GetHp(u->actor);
        }
        b->side[i].fF4 = n;
        b->side[i].f48 = 0;
        b->side[i].f4C = 6;
        b->side[i].f50 = 0;
        b->side[i].fB8 = 0;
        b->side[i].supportKind = -1;
        b->side[i].f100 = -1;
        b->side[i].f104 = -1;
        b->side[i].supportSkill = -1;
        b->side[i].supportAction = -1;
    }
    for (int i = 0; i < 4; i++) {
        BattleUnitView *u = (BattleUnitView *)l.At(i);
        if (u) {
            u->Fold();
            memset((&u->f1364), 0, 0x10);
            if (i < 2 && u->Has(8)) {
                int p = u->f14C;
                Rn g;
                for (int j = 0; j < 6; j++)
                    b->side[i].f3C[j] = g.Next() % 100 <= p;
            } else if (i == 0 && u->Has(0x40))
                Battle_RollExtraSkills(b, u->f14C);
        }
    }
    for (int i = 0; i < 6; i++)
        b->actions[i] = -1;
}
