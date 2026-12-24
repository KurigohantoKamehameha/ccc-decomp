extern "C" int g_ItemMenu;
extern "C" char ItemMenu_UpdateOpen_method[];
extern "C" int ItemMenu_IsState(int, void*);
extern "C" int ItemMenu_IsReady(void){ if (g_ItemMenu == 0) { return 0; } int r0 = ItemMenu_IsState((g_ItemMenu + 2700), (&ItemMenu_UpdateOpen_method)); return r0; }
