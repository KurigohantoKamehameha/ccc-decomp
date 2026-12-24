struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_OptionMenu;
extern "C" void OptionMenu_Close(void){ if (g_OptionMenu) { g_OptionMenu->v = 1; g_OptionMenu = 0; } }
