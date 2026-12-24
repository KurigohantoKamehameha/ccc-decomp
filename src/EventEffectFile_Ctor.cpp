struct S1;
struct S1 { int pak; int data; int id; };
extern "C" S1* EventEffectFile_Ctor(S1* p0){ p0->pak = -1; p0->data = 0; p0->id = -1; return p0; }
