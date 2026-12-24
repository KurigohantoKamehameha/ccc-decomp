#include "game/equip_funcs.h"
#include "game/flag_funcs.h"

int Equip_IsSlot0Locked(void)
{
    int result = Flag_Get(0x3B);
    if (result == 0) {
        return 0;
    }
    return 1;
}
