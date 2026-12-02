struct S1;
struct S1 { char pad0[0xD0]; int fD0; };
extern "C" S1* func_088B89AC();
extern "C" int func_088B8228(void){ int ret = 0x0; S1* r0 = func_088B89AC(); if (r0 != 0) { ret = r0->fD0; } return ret; }
