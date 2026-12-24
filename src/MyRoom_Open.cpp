#include "game/funcs.h"
#include "game/my_room.h"
extern "C" struct MyRoom *g_MyRoom;
extern "C" void MyRoom_Ctor(struct MyRoom *);

extern "C" bool MyRoom_Open(void)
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
