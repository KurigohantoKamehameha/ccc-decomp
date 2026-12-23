struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" void Surface_FlipLayer(S1* p0){ p0->f28 = (-p0->f28); }
