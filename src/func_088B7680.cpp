struct S1;
struct S1 { char pad0[0x20]; int f20; };
extern "C" S1* func_088B88CC();
extern "C" int func_088B7680(int p0, int p1, int p2){ S1* r0 = func_088B88CC(); if (r0 == 0) { return 0; } return ((r0->f20 & p2) != 0); }
