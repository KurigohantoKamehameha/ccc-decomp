#include "game/funcs.h"
struct T { char b[0x20C]; };
extern "C" struct T *g_MainMenuPacks;
extern "C" void MainMenuPacks_Ctor(struct T *);
extern "C" bool MainMenuPacks_Create(void){ if (!g_MainMenuPacks) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x20C); if (p) { MainMenuPacks_Ctor(p); r = p; } g_MainMenuPacks = r; } return g_MainMenuPacks != 0; }
