#include "game/field_funcs.h"

extern "C" int Pak_PendingCount();

int Field_IsLevelPakReady(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
