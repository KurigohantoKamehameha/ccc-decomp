#include "game/event_res_funcs.h"

int EventRes_GetCamBank(int p0, int p1)
{
    if ((p1 < 10) == 0) {
        return 0;
    }
    return ((p0 + (p1 << 3)) + 11072);
}
