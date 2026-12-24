#include "game/battle_hud_funcs.h"

struct S1 {
    char pad0[0x6E0];
    int dialogState;
    int dialogChoice;
};

int BattleHud_GetDialogResult(BattleHudView *battleHudView)
{
    S1 *p0 = (S1 *)battleHudView;
    if (!(p0->dialogState != 0)) {
        if (!(p0->dialogChoice == 0)) {
            if (!(p0->dialogChoice != 1)) {
                return -1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}
