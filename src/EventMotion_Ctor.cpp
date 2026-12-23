struct S1;
struct S1 { int f0; int f4; char pad8[0x40]; int f48; };
extern "C" S1* EventMotion_Ctor(S1* p0){ p0->f0 = -1; p0->f4 = -1; p0->f48 = -1; return p0; }
