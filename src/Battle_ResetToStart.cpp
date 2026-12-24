#include "game/battle.h"

extern "C" {
typedef struct Side {
    void *u[2];
} Side;

typedef struct Tab {
    int v[4];
} Tab;

extern Tab g_BattleBasePositions[2];
extern void BattleUnit_SetState(void *, int, int);
extern void BattleUnit_Show(void *, int, int, int);
extern void Battle_GetBasePositions(Battle *, int, Tab *, Tab *);
extern void Battle_PlaceUnits(Battle *, int);

void Battle_ResetToStart(Battle *battle)
{
    Side *s = ((Side *)battle->units);
    BattleUnit_SetState(s->u[0], 0, 0);
    BattleUnit_SetState(s->u[1], 0, 0);
    BattleUnit_Show(s->u[0], 0, 3, 0);
    BattleUnit_Show(s->u[0], 1, 2, 0);
    BattleUnit_Show(s->u[0], 0, 0, 0);
    Battle_GetBasePositions(battle, 2, &g_BattleBasePositions[0], &g_BattleBasePositions[1]);
    Battle_PlaceUnits(battle, 2);
}
}
