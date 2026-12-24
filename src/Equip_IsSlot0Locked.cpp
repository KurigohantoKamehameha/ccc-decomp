#include "game/equip_funcs.h"
#include "game/flag_funcs.h"
#include "game/story_flags.h"

int Equip_IsSlot0Locked(void)
{
    int result = Flag_Get(FLAG_EQUIP_SLOT0_LOCKED);
    if (result == 0) {
        return 0;
    }
    return 1;
}
