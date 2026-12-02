struct S1;
struct S1 { char pad0[0x324]; int f324; };
extern "C" S1* Battle_Get();
extern "C" int func_0884C410(void){ S1* r0 = Battle_Get(); if (!(r0 == 0)) { return r0->f324; } return -1; }
