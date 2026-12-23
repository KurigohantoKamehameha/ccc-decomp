#include "game/funcs.h"
struct T { char b[0x5F0]; };
extern "C" struct T *D_08B65650;
extern "C" void MyRoom_Ctor(struct T *);
extern "C" bool MyRoom_Open(void){ if (!D_08B65650) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x5F0); if (p) { MyRoom_Ctor(p); r = p; } D_08B65650 = r; } return D_08B65650 != 0; }
