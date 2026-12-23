#include "game/battle_unit.h"
#include "game/battle.h"
struct BattleUnitView : BattleUnit {
    bool Is(int k) const { return side == k; }
    int Side() const { return side; }
    bool Has(int m) const { return (f140 & m) != 0; }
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
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
extern "C" void BattleUnit_TickAilment(BattleUnitView *s, bool side)
{
    if (s->f140) {
        bool act = EffectType_TicksInPhase(s->f144, side);
        int ended = 0;
        if (act) {
            int loss = 0;
            int mp = 0;
            if (s->Has(1)) {
                loss = (int)((float)(Chara_GetMaxHp(s->actor) * s->f14C) / 100.0f);
                if (Chara_GetHp(s->actor) - loss <= 0)
                    loss = Chara_GetHp(s->actor) - 1;
                mp = loss;
            } else if (s->Has(2)) {
                loss = (int)((float)(s->turnDamage * s->f14C) / 100.0f);
                if (Chara_GetHp(s->actor) - loss <= 0)
                    loss = Chara_GetHp(s->actor) - 1;
            } else if (s->Has(4) || s->Has(0x20)) {
                loss = -1;
                Battle *b = Battle_Get();
                if (b) {
                    BattleUnitView *u = (BattleUnitView *)At(b->units, s->f154);
                    loss = Chara_GetMagic(u->actor);
                }
                int v = loss == -1 ? s->f14C : (int)((float)(loss * s->f14C) * 0.0625f);
                loss = v;
                if (s->Has(4) && s->f150 > 0)
                    loss = v * s->f150;
                if (Chara_GetHp(s->actor) - loss <= 0)
                    loss = Chara_GetHp(s->actor) - 1;
            }
            if (s->f144 != 3) {
                if (--s->f148 < 0)
                    ended = true;
            }
            if (loss > 0) {
                BattleUnit_ApplyHpMpLoss(s, loss, 0);
                int show = 1;
                if (side && s->side != 0 && s->side != 2)
                    show = 0;
                if (show) {
                    s->f4->f1364 = true;
                    s->f4->f1368 += loss;
                }
            }
            if (mp > 0) {
                Chara_AddHp(s->f4->actor, mp);
                int show = 1;
                if (side && ((BattleUnitView *)s->f4)->Side() && ((BattleUnitView *)s->f4)->Side() != 2)
                    show = 0;
                if (show) {
                    s->f4->f1364 = true;
                    s->f4->f136C += mp;
                }
            }
            if (Chara_GetHp(s->actor) <= 0)
                Chara_SetHp(s->actor, 1);
        }
        if (ended)
            BattleUnit_ClearAilment(s);
    }
}
