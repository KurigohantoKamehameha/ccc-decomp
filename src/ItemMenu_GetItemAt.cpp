extern "C" int Item_GetOwnedInCategory(int, int);
extern "C" int ItemMenu_GetItemAt(int p0, int p1){ int r0 = Item_GetOwnedInCategory(p1, 0x2); return r0; }
