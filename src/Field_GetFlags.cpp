struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* Field_Get();
extern "C" int Field_GetFlags(void){ int ret; S1* r0 = Field_Get(); if (r0 != 0) { ret = r0->f48; } else { ret = 0x0; } return ret; }
