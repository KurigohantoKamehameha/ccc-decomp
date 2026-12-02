struct S1;
struct S1 { int f0; char pad4[0x4]; int f8; int fC; };
extern "C" void func_088568A0(S1* p0, int p1, int p2){ p0->f0 = p1; p0->f8 = 0; p0->fC = p2; }
