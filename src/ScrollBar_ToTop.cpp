struct S1;
struct S1 { char pad0[0x24]; float f24; };
extern "C" void ScrollBar_ToTop(S1* p0){ p0->f24 = 0.0f; }
