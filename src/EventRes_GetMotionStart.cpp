#include "game/event_res_funcs.h"

int EventRes_GetMotionStart(int p0, int p1)
{
    if ((p1 < 15) == 0) {
        return 0;
    }
    return ((p0 + (p1 << 4)) + 11232);
}
