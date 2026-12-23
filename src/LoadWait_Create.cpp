#include "game/funcs.h"
struct T { char b[0x48]; };
extern "C" struct T *g_LoadWait;
extern "C" void LoadWait_Ctor(struct T *);
extern "C" bool LoadWait_Create(void){ if (!g_LoadWait) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x48); if (p) { LoadWait_Ctor(p); r = p; } g_LoadWait = r; } return g_LoadWait != 0; }
