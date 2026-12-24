#include "game/funcs.h"
#include "game/protos.h"
struct BattleUnit;

extern "C" {
extern int g_Camera;
void GameCamera_SetRoll(void *p0, float p1);
void GameCamera_StartRollStep(void *p0, int p1, float p2);
int BattleUnit_CheckCond(...);

int BattleUnit_StartRoll(float roll, BattleUnit *unit, int rollFrames, int param_4)
{
    int iVar1;

    if ((rollFrames < 0) || (iVar1 = (int)Battle_Get(), iVar1 == 0)) {
        return 0;
    }
    iVar1 = BattleUnit_CheckCond(unit, param_4);
    if (iVar1 != 0) {
        if (rollFrames == 0) {
            GameCamera_SetRoll((void *)g_Camera, roll);
        } else {
            GameCamera_StartRollStep((void *)g_Camera, rollFrames, roll);
        }
    }
    return iVar1;
}
}
