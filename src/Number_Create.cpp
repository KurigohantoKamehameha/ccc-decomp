#include "game/funcs.h"
struct T { char b[0x1]; };
extern "C" struct T *D_08A28C80;
extern "C" void Number_Ctor(struct T *);
extern "C" bool Number_Create(void){ if (!D_08A28C80) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x1); if (p) { Number_Ctor(p); r = p; } D_08A28C80 = r; } return D_08A28C80 != 0; }
