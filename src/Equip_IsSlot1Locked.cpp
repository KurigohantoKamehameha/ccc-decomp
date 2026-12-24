#include "game/equip_funcs.h"
#include "game/flag_funcs.h"

int Equip_IsSlot1Locked(void)
{
    int result = Flag_Get(0x3C);
    if (result == 0) {
        return 0;
    }
    return 1;
}
