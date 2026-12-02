struct S1;
struct S1 { char pad0[0x438]; int f438; };
extern "C" int func_08954C00(int);
extern "C" int func_08956594();
extern "C" int func_0884EB68(S1* p0){ if (!(p0->f438 == 0)) { func_08954C00(p0->f438); p0->f438 = 0; } int r1 = func_08956594(); return r1; }
