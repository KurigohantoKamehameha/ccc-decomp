struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_SaveMenu;
extern "C" void SaveMenu_Close(void){ if (g_SaveMenu) { g_SaveMenu->v = 1; g_SaveMenu = 0; } }
