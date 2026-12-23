#include "game/funcs.h"
struct T { char b[0x4C]; };
extern "C" struct T *g_TitleScene;
extern "C" void TitleScene_Ctor(struct T *);
extern "C" bool TitleScene_Create(void){ if (!g_TitleScene) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x4C); if (p) { TitleScene_Ctor(p); r = p; } g_TitleScene = r; } return g_TitleScene != 0; }
