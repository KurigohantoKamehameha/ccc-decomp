struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* Field_Get();
extern "C" void Field_SetPointTable(int p0){ S1* r0 = Field_Get(); if (r0 != 0) { r0->f54 = p0; return; } return; }
