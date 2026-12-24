#include "game/battle_unit_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/camera_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleUnit_FreeCamBank(BattleUnit *battleUnit)
{
    (*(int *)((char *)g_Camera + 0x55C)) = 0;
    CamBank_Delete((CamBank *)(*(void **)((char *)battleUnit + 0x12EC)));
}

#ifdef __cplusplus
}
#endif
