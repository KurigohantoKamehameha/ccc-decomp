#include "game/funcs.h"

extern "C" int MyRoom_HasFlag4A(void)
{
    int r0 = Flag_Get(0x4A);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}
