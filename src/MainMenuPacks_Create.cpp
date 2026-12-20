#include "game/funcs.h"
struct T { char b[0x20C]; };
extern "C" struct T *D_08A28BE8;
extern "C" void MainMenuPacks_Ctor(struct T *);
extern "C" bool MainMenuPacks_Create(void){ if (!D_08A28BE8) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x20C); if (p) { MainMenuPacks_Ctor(p); r = p; } D_08A28BE8 = r; } return D_08A28BE8 != 0; }
