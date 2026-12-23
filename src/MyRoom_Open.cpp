#include "game/funcs.h"
#include "game/my_room.h"
extern "C" struct MyRoom *D_08B65650;
extern "C" void MyRoom_Ctor(struct MyRoom *);
extern "C" bool MyRoom_Open(void){ if (!D_08B65650) { struct MyRoom *r = 0; struct MyRoom *p = (struct MyRoom *)Mem_New(0x5F0); if (p) { MyRoom_Ctor(p); r = p; } D_08B65650 = r; } return D_08B65650 != 0; }
