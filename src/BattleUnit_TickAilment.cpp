#include "game/battle_unit.h"
#include "game/battle.h"

struct BattleUnitView : BattleUnit {
    bool Is(int k) const { return side == k; }

    int Side() const { return side; }

    bool Has(int m) const { return (ailmentFlags & m) != 0; }
};

extern "C" {
bool EffectType_TicksInPhase(int, bool);
int Chara_GetMaxHp(Actor *);
int Chara_GetHp(Actor *);
int Chara_GetMagic(Actor *);
void BattleUnit_ApplyHpMpLoss(BattleUnitView *, int, int);
void Chara_AddHp(Actor *, int);
void Chara_SetHp(Actor *, int);
void BattleUnit_ClearAilment(BattleUnitView *);
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

extern "C" void BattleUnit_TickAilment(BattleUnitView *unit, bool side)
{
    if (unit->ailmentFlags) {
        bool act = EffectType_TicksInPhase(unit->ailmentKind, side);
        int ended = 0;
        if (act) {
            int loss = 0;
            int mp = 0;
            if (unit->Has(1)) {
                loss = (int)((float)(Chara_GetMaxHp(unit->actor) * unit->ailmentValue) / 100.0f);
                if (Chara_GetHp(unit->actor) - loss <= 0)
                    loss = Chara_GetHp(unit->actor) - 1;
                mp = loss;
            } else if (unit->Has(2)) {
                loss = (int)((float)(unit->turnDamage * unit->ailmentValue) / 100.0f);
                if (Chara_GetHp(unit->actor) - loss <= 0)
                    loss = Chara_GetHp(unit->actor) - 1;
            } else if (unit->Has(4) || unit->Has(0x20)) {
                loss = -1;
                Battle *b = Battle_Get();
                if (b) {
                    BattleUnitView *u = (BattleUnitView *)At(b->units, unit->ailmentSource);
                    loss = Chara_GetMagic(u->actor);
                }
                int v = loss == -1 ? unit->ailmentValue : (int)((float)(loss * unit->ailmentValue) * 0.0625f);
                loss = v;
                if (unit->Has(4) && unit->ailmentStacks > 0)
                    loss = v * unit->ailmentStacks;
                if (Chara_GetHp(unit->actor) - loss <= 0)
                    loss = Chara_GetHp(unit->actor) - 1;
            }
            if (unit->ailmentKind != 3) {
                if (--unit->ailmentTurns < 0)
                    ended = true;
            }
            if (loss > 0) {
                BattleUnit_ApplyHpMpLoss(unit, loss, 0);
                int show = 1;
                if (side && unit->side != 0 && unit->side != 2)
                    show = 0;
                if (show) {
                    unit->foe->hasTickResult = true;
                    unit->foe->tickDamage += loss;
                }
            }
            if (mp > 0) {
                Chara_AddHp(unit->foe->actor, mp);
                int show = 1;
                if (side && ((BattleUnitView *)unit->foe)->Side() && ((BattleUnitView *)unit->foe)->Side() != 2)
                    show = 0;
                if (show) {
                    unit->foe->hasTickResult = true;
                    unit->foe->tickMpLoss += mp;
                }
            }
            if (Chara_GetHp(unit->actor) <= 0)
                Chara_SetHp(unit->actor, 1);
        }
        if (ended)
            BattleUnit_ClearAilment(unit);
    }
}
