struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_StatusMenu;
extern "C" void StatusMenu_Close(void){ if (g_StatusMenu) { g_StatusMenu->v = 1; g_StatusMenu = 0; } }
