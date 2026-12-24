#include "game/battle.h"
#include "game/battle_unit.h"
extern "C" {
void Flag_Split(unsigned, int *, int *);
}
struct Chara;

struct BattleUnitView : BattleUnit {
    int Shown(int sd) const
    {
        int r = 1;
        if (sd && side != 0 && side != 2)
            r = 0;
        return r;
    }

    void Clear(int i, int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[i].flags[word] &= ~(1 << bit);
        effectTurns[i][j] = 0;
        effectAmounts[i][j] = 0;
        effectTypes[i][j] = 0;
        effectIds[i][j] = 0;
    }
};

inline bool Any(BattleUnitView *u)
{
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 3; j++)
            if (u->effects[i].flags[j])
                return true;
    return false;
}

struct Snd {
    int f0;
    char q[0x20];
    int f24;
};

extern "C" {
extern Snd *g_Sound;
bool EffectType_TicksInPhase(int, bool);
int Chara_GetMaxHp(Chara *);
int Chara_GetMaxMp(Chara *);
void Chara_AddHp(Chara *, int);
void Chara_AddMp(Chara *, int);
void Sound_StopVoice(Snd *, int, int);
}

struct Chan {
    char p[0x20];
    int f20;
};

inline void FadeBgm(Battle *b, int n)
{
    Snd *snd = g_Sound;
    Chan *c = (Chan *)((char *)snd + 4);
    if (c->f20 != b->track) {
        Sound_StopVoice(snd, 0, n);
        b->trackPending = true;
        b->trackFade = n;
    }
}

inline bool HasAt(EffectGroup *g, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (g[i].flags[word] & (1 << bit)) != 0;
}

extern "C" void BattleUnit_TickBuffs(BattleUnitView *unit, bool side)
{
    if (Any(unit)) {
        for (int i = 0; i < 7; i++) {
            for (int j = 0; j < 35; j++) {
                if (HasAt(unit->effects, i, j)) {
                    bool act = EffectType_TicksInPhase(unit->effectTypes[i][j], side);
                    int ended = 0;
                    if (act) {
                        if (j == 0x13) {
                            int v = Chara_GetMaxHp(((Chara *)unit->actor)) * unit->effectTurns[i][j] / 100;
                            if (v > 0) {
                                Chara_AddHp(((Chara *)unit->actor), v);
                                if (unit->Shown(side)) {
                                    {
                                        int one = 1;
                                        unit->hasTickResult = one;
                                    }
                                    unit->tickMpLoss += v;
                                }
                            }
                        } else if (j == 0x1E) {
                            int v = Chara_GetMaxMp(((Chara *)unit->actor)) * unit->effectTurns[i][j] / 100;
                            if (v > 0) {
                                Chara_AddMp(((Chara *)unit->actor), v);
                                if (unit->Shown(side)) {
                                    {
                                        int one = 1;
                                        unit->hasTickResult = one;
                                    }
                                    unit->tickRecovery += v;
                                }
                            }
                        }
                        if (unit->effectTypes[i][j] != 3) {
                            if (--unit->effectAmounts[i][j] < 0)
                                ended = 1;
                        }
                    }
                    if (ended) {
                        if (j == 0x1B) {
                            Battle *b = Battle_Get();
                            if (b)
                                FadeBgm(b, 15);
                        }
                        unit->Clear(i, j);
                    }
                }
            }
        }
    }
}
