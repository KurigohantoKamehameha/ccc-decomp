#include "game/funcs.h"
struct T { char b[0xE0]; };
extern "C" struct T *D_08B64F90;
extern "C" void EventUI_Ctor(struct T *);
extern "C" bool EventUI_Create(void){ if (!D_08B64F90) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xE0); if (p) { EventUI_Ctor(p); r = p; } D_08B64F90 = r; } return D_08B64F90 != 0; }
