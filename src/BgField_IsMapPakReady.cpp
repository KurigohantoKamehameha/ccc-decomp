#include "game/bg_field_funcs.h"

extern "C" int Pak_PendingCount(int);

int BgField_IsMapPakReady(int a)
{
    if (!Pak_PendingCount(a))
        return 1;
    return 0;
}
