#include "game/inventory_funcs.h"
#include "game/money_funcs.h"
#include "game/sound_funcs.h"
#include "game/treasure_funcs.h"
#include "game/sound_globals.h"

extern "C" {

unsigned int Treasure_GiveItem(unsigned int param_1, unsigned int param_2, unsigned int param_3)
{
    int zv_ = 0;
    int iVar1;
    unsigned int uVar2;

    if ((param_1 & param_2) == 0xffffffff) {
        Money_Add(param_3);
        uVar2 = 2;
    } else {
        iVar1 = Inventory_Add(param_1, param_2, param_3);
        if (iVar1 == 2) {
            uVar2 = Treasure_GetMessageKind(param_1, param_2, 1);
        } else {
            uVar2 = Treasure_GetMessageKind(param_1, param_2, 0);
        }
    }
    Treasure_SetTextVars(param_1, param_2, param_3);
    Sound_PlaySeIndex((Sound *)g_Sound, 0x17, zv_, 0, 0x7f, 0x40);
    return uVar2;
}
}
