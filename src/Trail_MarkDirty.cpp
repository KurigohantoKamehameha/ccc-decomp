struct S1;
struct S1 { char pad0[0xC]; signed char fC; };
extern "C" void Trail_MarkDirty(S1* p0){ p0->fC = (p0->fC | 0x1); }
