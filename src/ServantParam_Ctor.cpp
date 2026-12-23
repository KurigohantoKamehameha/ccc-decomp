struct S1;
struct S1 { char pad0[0x6A]; short f6A; };
extern "C" S1* ServantParam_Ctor(S1* p0){ p0->f6A = 0; return p0; }
