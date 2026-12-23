struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int LayoutScript_SetLayer(int, int, int);
extern "C" void LayoutMob_SetLayer(S1* p0, int p1){ if (p0 == 0) { return; } LayoutScript_SetLayer(p0->f4, p1, p0->f4); return; }
