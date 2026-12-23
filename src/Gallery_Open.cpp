#include "game/funcs.h"
struct T { char b[0x1E0]; };
extern "C" struct T *D_08B64F94;
extern "C" void Gallery_Ctor(struct T *);
extern "C" bool Gallery_Open(void){ if (!D_08B64F94) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x1E0); if (p) { Gallery_Ctor(p); r = p; } D_08B64F94 = r; } return D_08B64F94 != 0; }
