#include "game/flag_funcs.h"
#include "game/my_room_funcs.h"

int MyRoom_HasFlag4A(MyRoom *myRoom)
{
    int r0 = Flag_Get(0x4A);
    if (r0 == 0) {
        return 0;
    }
    return 0x1;
}
