#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/sound_funcs.h"
#include "game/flag_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/sound_globals.h"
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

inline bool Any(BattleUnitView *unit)
{
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 3; j++)
            if (unit->effects[i].flags[j])
                return true;
    return false;
}

extern "C" {
bool EffectType_TicksInPhase(int, bool);
}

struct Chan {
    char p[0x20];
    int f20;
};

inline void FadeBgm(Battle *battle, int n)
{
    Sound *snd = g_Sound;
    Chan *chan = (Chan *)((char *)snd + 4);
    if (chan->f20 != battle->track) {
        Sound_StopVoice((Sound *)snd, 0, n);
        battle->trackPending = true;
        battle->trackFade = n;
    }
}

inline bool HasAt(EffectGroup *group, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (group[i].flags[word] & (1 << bit)) != 0;
}

void BattleUnit_TickBuffs(BattleUnitView *unit, bool side)
{
    if (Any(unit)) {
        for (int i = 0; i < 7; i++) {
            for (int j = 0; j < 35; j++) {
                if (HasAt(unit->effects, i, j)) {
                    bool act = EffectType_TicksInPhase(unit->effectTypes[i][j], side);
                    int ended = 0;
                    if (act) {
                        if (j == 0x13) {
                            int v = Chara_GetMaxHp((Actor *)((Chara *)unit->actor)) * unit->effectTurns[i][j] / 100;
                            if (v > 0) {
                                Chara_AddHp((Actor *)((Chara *)unit->actor), v);
                                if (unit->Shown(side)) {
                                    {
                                        int one = 1;
                                        unit->hasTickResult = one;
                                    }
                                    unit->tickMpLoss += v;
                                }
                            }
                        } else if (j == 0x1E) {
                            int v = Chara_GetMaxMp((Actor *)((Chara *)unit->actor)) * unit->effectTurns[i][j] / 100;
                            if (v > 0) {
                                Chara_AddMp((Actor *)((Chara *)unit->actor), v);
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
                            Battle *battle = Battle_Get();
                            if (battle)
                                FadeBgm(battle, 15);
                        }
                        unit->Clear(i, j);
                    }
                }
            }
        }
    }
}
