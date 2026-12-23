struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* Field_Get();
extern "C" void Field_ClearFlag(int p0){ S1* r0 = Field_Get(); if (r0 == 0) { return; } r0->f48 = (r0->f48 & (~p0)); return; }
