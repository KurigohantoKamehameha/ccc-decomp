struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int Mob_FindPart(int, int, int);
extern "C" int Layout_FindPart(S1* p0, int p1){ if (!(p0->f0 != 0)) { return -1; } int r0 = Mob_FindPart(p0->f0->f4, p1, p0->f0->f4); return r0; }
