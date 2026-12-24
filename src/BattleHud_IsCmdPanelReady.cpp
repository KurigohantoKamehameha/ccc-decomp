#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"

unsigned char BattleHud_IsCmdPanelReady(BattleHud *hud)
{
    int status = hud->cmdPanelKind;
    if (status == 0 || status == 1) {
        struct {
            BattleHud *hud;
            int ready;
        } volatile saved;

        saved.hud = hud;
        int initial = 0;
        saved.ready = initial;
        int complete = Layout_IsMotionStop((Layout *)hud);
        hud = saved.hud;
        status = saved.ready;
        if (complete && !hud->revealing) {
            status = 1;
        }
        return (unsigned char)status;
    }
    return 1;
}
