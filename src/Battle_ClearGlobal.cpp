#include "game/battle_funcs.h"
#include "game/battle.h"

#ifdef __cplusplus
extern "C" {
#endif

void Battle_ClearGlobal(void)
{
    g_Battle = 0;
    Battle_ClearGlobalStub();
}

#ifdef __cplusplus
}
#endif
