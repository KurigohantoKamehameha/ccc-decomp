struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int Surface_FlipLayer(S1*, int, int);
extern "C" void Surface_NegateLayer(S1* p0){ if (!((p0->f28 < 14) != 0)) { Surface_FlipLayer(p0, (p0->f28 + 1), (p0->f28 < 14)); return; } p0->f28 = (-(p0->f28 + 1)); return; }
