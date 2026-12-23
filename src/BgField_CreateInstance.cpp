#include "game/funcs.h"
struct T { char b[0x200]; };
extern "C" struct T *D_08A2B580;
extern "C" void BgField_Ctor(struct T *);
extern "C" bool BgField_CreateInstance(void){ if (!D_08A2B580) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x200); if (p) { BgField_Ctor(p); r = p; } D_08A2B580 = r; } return D_08A2B580 != 0; }
