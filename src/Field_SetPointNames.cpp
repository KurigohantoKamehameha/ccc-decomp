struct S1;
struct S1 { char pad0[0x58]; int f58; };
extern "C" S1* Field_Get();
extern "C" void Field_SetPointNames(int p0){ S1* r0 = Field_Get(); if (r0 != 0) { r0->f58 = p0; return; } return; }
