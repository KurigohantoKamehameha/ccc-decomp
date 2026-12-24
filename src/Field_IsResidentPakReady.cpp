#include "game/field_funcs.h"

extern "C" int Pak_PendingCount();

int Field_IsResidentPakReady(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
