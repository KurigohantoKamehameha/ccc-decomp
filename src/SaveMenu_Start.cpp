#include "game/save_menu.h"

extern "C" SaveMenu* g_SaveMenu;
extern "C" char SaveMenu_UpdateOpen_method[];
extern "C" int SaveMenu_IsState(void*, void*);
extern "C" int SaveMenu_SetPhase(void*, int);
extern "C" void SaveMenu_Start(void){ if (!(g_SaveMenu == 0)) { int r0 = SaveMenu_IsState(((char*)g_SaveMenu + 332), (&SaveMenu_UpdateOpen_method)); if (!(r0 == 0)) { if (!(g_SaveMenu->state.phase != 0)) { SaveMenu_SetPhase(((char*)g_SaveMenu + 332), 0x1); } } } return; }
