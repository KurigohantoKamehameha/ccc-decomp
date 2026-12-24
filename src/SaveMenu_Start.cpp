struct S1;
struct S1 { char pad0[0x15C]; int f15C; };
extern "C" S1* g_SaveMenu;
extern "C" char SaveMenu_UpdateOpen_method[];
extern "C" int SaveMenu_IsState(void*, void*);
extern "C" int SaveMenu_SetPhase(void*, int);
extern "C" void SaveMenu_Start(void){ if (!(g_SaveMenu == 0)) { int r0 = SaveMenu_IsState(((char*)g_SaveMenu + 332), (&SaveMenu_UpdateOpen_method)); if (!(r0 == 0)) { if (!(g_SaveMenu->f15C != 0)) { SaveMenu_SetPhase(((char*)g_SaveMenu + 332), 0x1); } } } return; }
