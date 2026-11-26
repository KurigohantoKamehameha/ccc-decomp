/* 0x08974B58 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" int func_089745EC(S1*, int);
extern "C" void func_08974B58(S1* p0){ if (!(p0->f0 == 19)) { func_089745EC(p0, 1); } return; }
