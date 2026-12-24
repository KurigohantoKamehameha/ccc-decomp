#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/rng.h"

struct BattleUnitView : BattleUnit {
    bool Has(unsigned int m) const { return (ailmentFlags & m) != 0; }

    void Fold()
    {
        int d = turnDamage;
        turnDamage = 0;
        totalDamage += d;
    }
};

extern "C" {
int Chara_GetHp(Actor *);
void *memset(void *, int, int);
int rand(void);
void Battle_RollExtraSkills(Battle *, int);
}

extern "C" void Battle_ResetCmds(Battle *battle)
{
    BattleUnitArray &l = battle->units;
    battle->actionIdx = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            battle->side[i].cmd[j] = 0;
            battle->side[i].skillUsed[j] = 0;
            battle->side[i].used[j] = 0;
            battle->side[i].hiddenRolls[j] = 0;
            battle->side[i].results[j] = 0;
            battle->side[i].paralyzed[j] = 0;
            battle->side[i].freeCmds[j] = 0;
        }
        battle->side[i].extraAttackCount = 0;
        battle->side[i].chainCount = 0;
        int n = 0;
        int has = l.At(i) != 0;
        if (has) {
            BattleUnitView *u = (BattleUnitView *)l.At(i);
            n = Chara_GetHp(u->actor);
        }
        battle->side[i].startHp = n;
        battle->side[i].pickedCmd = 0;
        battle->side[i].cmdCount = 6;
        battle->side[i].mpUsed = 0;
        battle->side[i].houguCount = 0;
        battle->side[i].supportKind = -1;
        battle->side[i].supportCategory = -1;
        battle->side[i].supportItem = -1;
        battle->side[i].supportSkill = -1;
        battle->side[i].supportAction = -1;
    }
    for (int i = 0; i < 4; i++) {
        BattleUnitView *u = (BattleUnitView *)l.At(i);
        if (u) {
            u->Fold();
            memset((&u->hasTickResult), 0, 0x10);
            if (i < 2 && u->Has(8)) {
                int p = u->ailmentValue;
                Rng g;
                for (int j = 0; j < 6; j++)
                    battle->side[i].paralyzed[j] = g.Next() % 100 <= p;
            } else if (i == 0 && u->Has(0x40))
                Battle_RollExtraSkills(battle, u->ailmentValue);
        }
    }
    for (int i = 0; i < 6; i++)
        battle->actions[i] = -1;
}
