#include "game/funcs.h"
struct T { char b[0x4C]; };
extern "C" struct T *D_08A2B530;
extern "C" void TitleScene_Ctor(struct T *);
extern "C" bool TitleScene_Create(void){ if (!D_08A2B530) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x4C); if (p) { TitleScene_Ctor(p); r = p; } D_08A2B530 = r; } return D_08A2B530 != 0; }
