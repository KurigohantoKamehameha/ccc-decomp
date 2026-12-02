struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int func_08824E4C(int);
extern "C" int func_088BC620(S1* p0){ if (p0 == 0) { return 0; } int r0 = func_08824E4C(p0->f28); return r0; }
