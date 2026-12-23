#include "game/funcs.h"
#include "game/bg_field.h"
extern "C" struct BgField *D_08A2B580;
extern "C" void BgField_Ctor(struct BgField *);
extern "C" bool BgField_CreateInstance(void){ if (!D_08A2B580) { struct BgField *r = 0; struct BgField *p = (struct BgField *)Mem_New(0x200); if (p) { BgField_Ctor(p); r = p; } D_08A2B580 = r; } return D_08A2B580 != 0; }
