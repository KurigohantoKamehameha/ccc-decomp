struct S1;
struct S1 { int handle; int id; };
extern "C" S1* EventSoundBank_Ctor(S1* p0){ p0->handle = -1; p0->id = -1; return p0; }
