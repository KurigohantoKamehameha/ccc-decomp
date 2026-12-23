struct S1;
struct S1 { int f0; int f4; int f8; unsigned char fC; unsigned char fD; };
extern "C" S1* BattleProp_Ctor(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f8 = -1; p0->fC = 0; p0->fD = 0x1; return p0; }
