struct S1;
struct S1 { char pad0[0x1F4]; int f1F4; int f1F8; int f1FC; };
extern "C" void FieldScene_ClearFade(S1* p0){ p0->f1F8 = 0; p0->f1F4 = 0; p0->f1FC = 0; }
