#include "game/funcs.h"
struct T { char b[0x50]; };
extern "C" struct T *D_08A2B650;
extern "C" void DemoScene_Ctor(struct T *);
extern "C" bool DemoScene_Create(void){ if (!D_08A2B650) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x50); if (p) { DemoScene_Ctor(p); r = p; } D_08A2B650 = r; } return D_08A2B650 != 0; }
