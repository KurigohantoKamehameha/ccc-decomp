#include "game/funcs.h"
struct T { char b[0x48]; };
extern "C" struct T *D_08A2B648;
extern "C" void LoadWait_Ctor(struct T *);
extern "C" bool LoadWait_Create(void){ if (!D_08A2B648) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x48); if (p) { LoadWait_Ctor(p); r = p; } D_08A2B648 = r; } return D_08A2B648 != 0; }
