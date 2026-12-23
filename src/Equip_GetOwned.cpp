struct S1;
struct S1 { int f0; };
extern "C" int Equip_GetOwnedAt(int, int);
extern "C" int Equip_GetOwned(int p0, S1* p1, int p2){ int r0 = Equip_GetOwnedAt(p0, p2); if (r0 == 0) { return 0; } p1->f0 = r0; return 0x1; }
