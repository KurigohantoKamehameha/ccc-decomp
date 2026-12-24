#include "game/flag_funcs.h"
#include "game/select_funcs.h"

extern "C" {
int Select_GetAreaId(Select *select, int p1)
{
    switch (p1) {
    case 0:
        return 0x19;
    case 1:
        return 0x1A;
    case 2:
        return 0x18;
    case 3: {
        int r = -1;
        if (!Flag_Get(0x11DB)) {
            r = Flag_Get(0x8B) ? 0x21 : 0x20;
        }
        return r;
    }
    case 4: {
        if (Flag_Get(0x2A)) {
            if (Flag_Get(0x11DB))
                return 0x1E;
            return -1;
        }
        return Flag_Get(0x66) ? 0x23 : 0x1E;
    }
    }
    return -1;
}
}
