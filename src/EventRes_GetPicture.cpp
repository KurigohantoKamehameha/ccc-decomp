#include "game/event_res_funcs.h"

int EventRes_GetPicture(int p0, int p1)
{
    if ((p1 < 10) == 0) {
        return 0;
    }
    return ((p0 + ((p1 << 7) - (p1 << 4))) + 8512);
}
