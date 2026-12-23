#include "game/battle.h"

extern "C" { void Flag_Split(unsigned, int *, int *); }
struct BattleUnitView : BattleUnit {
    void Clear(int i, int j) { int word, bit; Flag_Split(j, &word, &bit); effects[i].flags[word] &= ~(1 << bit); effectTurns[i][j] = 0; effectAmounts[i][j] = 0; effectTypes[i][j] = 0; effectIds[i][j] = 0; }
};
inline bool HasAt(EffectGroup *g, int i, int j) { int word, bit; Flag_Split(j, &word, &bit); return (g[i].flags[word] & (1 << bit)) != 0; }
inline int Get(int (*t)[35], int i, int j) { return t[i][j]; }
extern "C" {
extern const int D_089B2858[21], D_089B28AC[21];
void BattleUnit_AddEffect(void *, int, int, int, int, int, int, int);
bool BattleUnit_StealBuffs(BattleUnitView *u, void *arg)
{
    bool r = false;
    for (unsigned int k = 0; k < 21; k++) {
        for (int i = 0; i < 7; i++) {
            if (HasAt(u->effects, i, D_089B2858[k])) {
                r = true;
                BattleUnit_AddEffect(arg, D_089B28AC[k], Get(u->effectIds, i, D_089B2858[k]), i, Get(u->effectTypes, i, D_089B2858[k]), Get(u->effectAmounts, i, D_089B2858[k]), Get(u->effectTurns, i, D_089B2858[k]), 0);
                u->Clear(i, D_089B2858[k]);
            }
        }
    }
    return r;
}
}
