struct S1;
struct S1 { char pad0[0x68]; int f68; };
extern "C" S1* Field_Get();
extern "C" int Field_GetEnemyKind(void){ int ret; S1* r0 = Field_Get(); if (r0 != 0) { ret = r0->f68; } else { ret = -1; } return ret; }
