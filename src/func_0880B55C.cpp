struct S1;
struct S1 { char pad0[0xA10]; int fA10; int fA14; };
extern "C" int Actor_ShowGlasses(S1*, int);
extern "C" int func_0880B55C(S1* p0, int p1, int p2){ p0->fA10 = p1; p0->fA14 = p2; if (!((p1 & 0x1) == 0)) { int r1 = Actor_ShowGlasses(p0, 0x1); return r1; } int r0 = Actor_ShowGlasses(p0, 0); return r0; }
