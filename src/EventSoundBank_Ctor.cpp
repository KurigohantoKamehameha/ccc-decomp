struct S1;
struct S1 { int f0; int f4; };
extern "C" S1* EventSoundBank_Ctor(S1* p0){ p0->f0 = -1; p0->f4 = -1; return p0; }
