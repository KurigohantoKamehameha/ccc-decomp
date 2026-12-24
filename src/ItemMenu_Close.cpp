struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_ItemMenu;
extern "C" void ItemMenu_Close(void){ if (g_ItemMenu) { g_ItemMenu->v = 1; g_ItemMenu = 0; } }
