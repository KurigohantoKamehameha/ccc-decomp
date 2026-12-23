struct S1;
struct S1 { char pad0[0x5C]; int f5C; };
extern "C" S1* Field_Get();
extern "C" void Field_SetScriptTable(int p0){ S1* r0 = Field_Get(); if (r0 != 0) { r0->f5C = p0; return; } return; }
