#include "game/funcs.h"
struct T { char b[0x1A0]; };
extern "C" struct T *D_08A28F28;
extern "C" void TimeIcon_Ctor(struct T *);
extern "C" bool TimeIcon_Create(void){ if (!D_08A28F28) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x1A0); if (p) { TimeIcon_Ctor(p); r = p; } D_08A28F28 = r; } return D_08A28F28 != 0; }
