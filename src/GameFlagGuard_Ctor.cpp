struct S1;
struct S1 { unsigned char f0; };
extern "C" S1* GameFlagGuard_Ctor(S1* p0){ p0->f0 = 0; return p0; }
