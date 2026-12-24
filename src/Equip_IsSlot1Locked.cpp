#include "game/equip_funcs.h"
#include "game/flag_funcs.h"
#include "game/story_flags.h"

int Equip_IsSlot1Locked(void)
{
    int result = Flag_Get(FLAG_EQUIP_SLOT1_LOCKED);
    if (result == 0) {
        return 0;
    }
    return 1;
}
