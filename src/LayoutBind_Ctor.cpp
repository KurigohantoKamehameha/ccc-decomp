struct S1;
struct S1 { short f0; short f2; int f4; };
extern "C" S1* LayoutBind_Ctor(S1* p0){ p0->f0 = -1; p0->f2 = -1; p0->f4 = -1; return p0; }
