/* 0x08977140 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x64]; int f64; char pad68[0x24]; int f8C; };
extern "C" int func_0897724C(int);
extern "C" int func_0897718C();
extern "C" void func_08977140(S1* p0){ if (p0->f64 == 1) { func_0897724C(p0->f8C); return; } if (p0->f64 == 0) { func_0897718C(); return; } return; }
