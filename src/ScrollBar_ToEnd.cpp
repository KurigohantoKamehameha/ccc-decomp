struct S1;
struct S1 { char pad0[0x20]; float f20; float f24; };
extern "C" void ScrollBar_ToEnd(S1* p0){ p0->f24 = p0->f20; }
