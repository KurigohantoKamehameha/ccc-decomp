struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_088E5170(int, int, int);
extern "C" int func_088B9E00(S1* p0, int p1){ if (!(p0 != 0)) { return -1; } int r0 = func_088E5170(p0->f4, p1, p0->f4); return r0; }
