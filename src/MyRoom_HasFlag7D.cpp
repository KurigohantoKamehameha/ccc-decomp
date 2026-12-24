#include "game/funcs.h"

extern "C" int MyRoom_HasFlag7D(void)
{
    int r0 = Flag_Get(0x7D);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}
