struct S1;
struct S1 { char pad0[0x200]; unsigned char f200; };
extern "C" S1* func_08967710();
extern "C" int func_08968A68(void){ int ret; S1* r0 = func_08967710(); if (r0 != 0) { ret = r0->f200; } else { ret = 0x0; } return ret; }
