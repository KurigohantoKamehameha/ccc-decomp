struct S1;
struct S2;
struct S1 { char pad0[0x4]; int f4; };
struct S2 { int f0; };
extern "C" int Mob_GetPartImage(int, int, int);
extern "C" int func_088B9CD0(S1* p0, int p1, S2* p2){ if (p0 == 0) { return 0; } if (p0->f4 == 0) { return 0; } int r0 = Mob_GetPartImage(p0->f4, p1, 0); if (r0 < 0) { return 0; } p2->f0 = r0; return 0x1; }
