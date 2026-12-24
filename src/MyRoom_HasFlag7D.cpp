#include "game/funcs.h"
struct MyRoom;

extern "C" int MyRoom_HasFlag7D(MyRoom *myRoom)
{
    int r0 = Flag_Get(0x7D);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}
