#include "game/battle_hud_funcs.h"
#include "game/battle_hud_globals.h"

extern "C" {

int BattleHud_GetHelpKind(void)
{
    switch (g_BattleHelpImage) {
    case 0x1F40095:
        return 0;
    case 0x1F40098:
        return 1;
    case 0x1F40097:
        return 2;
    case 0x1F40093:
        return 3;
    case 0x1F40099:
        return 4;
    case 0x1F40094:
        return 5;
    case 0x1F400A5:
        return 6;
    }
    return 7;
}
}
