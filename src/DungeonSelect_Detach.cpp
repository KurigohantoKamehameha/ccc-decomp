struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_DungeonSelect;
extern "C" void DungeonSelect_Detach(void){ if (g_DungeonSelect) { g_DungeonSelect->v = 1; g_DungeonSelect = 0; } }
