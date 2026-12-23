#include "game/funcs.h"
struct T { char b[0x180]; };
extern "C" struct T *D_08A2B548;
extern "C" void FieldDialog_Ctor(struct T *);
extern "C" bool FieldDialog_Create(void){ if (!D_08A2B548) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x180); if (p) { FieldDialog_Ctor(p); r = p; } D_08A2B548 = r; } return D_08A2B548 != 0; }
