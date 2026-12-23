struct S1;
struct S1 { int f0; };
extern "C" int Item_GetOwnedInCategory(int, int);
extern "C" int Item_GetOwned(int p0, S1* p1){ int r0 = Item_GetOwnedInCategory(p0, 0x2); if (r0 == 0) { return 0; } p1->f0 = r0; return 0x1; }
