#include "game/my_room.h"
#include "game/mem_funcs.h"
#include "game/my_room_funcs.h"
extern "C" struct MyRoom *g_MyRoom;

bool MyRoom_Open(void)
{
    if (!g_MyRoom) {
        struct MyRoom *r = 0;
        struct MyRoom *p = (struct MyRoom *)Mem_New(0x5F0);
        if (p) {
            MyRoom_Ctor(p);
            r = p;
        }
        g_MyRoom = r;
    }
    return g_MyRoom != 0;
}
