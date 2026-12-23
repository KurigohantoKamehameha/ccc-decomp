struct S1;
struct S1 { char pad0[0x18]; int f18; char pad1C[0x4]; int f20; };
extern "C" void FadeRect_FadeIn(S1* p0){ p0->f18 = 0; p0->f20 = 0x1; }
