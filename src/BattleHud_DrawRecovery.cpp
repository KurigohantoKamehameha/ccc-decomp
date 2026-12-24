#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_hud.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleHud_DrawRecovery(BattleHud *hud)
{
    int var_s0;
    int var_s2;
    void *var_s1;

    var_s2 = 0;
    var_s1 = hud;
    var_s0 = ((void *)((char *)hud->recoveryLayouts));
    do {
        if ((*(unsigned char *)((char *)var_s1 + 0x78C)) != 0) {
            Layout_Draw(var_s0);
        }
        var_s2 += 1;
        var_s1 = (void *)((signed char *)var_s1 + 0x20);
        var_s0 += 0x60;
    } while (var_s2 < 2);
}

#ifdef __cplusplus
}
#endif
