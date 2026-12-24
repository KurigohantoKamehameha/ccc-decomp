struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_EquipMenu;
extern "C" void EquipMenu_Close(void){ if (g_EquipMenu) { g_EquipMenu->v = 1; g_EquipMenu = 0; } }
