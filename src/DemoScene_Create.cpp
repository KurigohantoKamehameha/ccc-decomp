#include "game/funcs.h"
struct T { char b[0x50]; };
extern "C" struct T *g_DemoScene;
extern "C" void DemoScene_Ctor(struct T *);
extern "C" bool DemoScene_Create(void){ if (!g_DemoScene) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x50); if (p) { DemoScene_Ctor(p); r = p; } g_DemoScene = r; } return g_DemoScene != 0; }
