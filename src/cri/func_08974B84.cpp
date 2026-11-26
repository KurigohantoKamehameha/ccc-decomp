/* 0x08974B84 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" void func_089746C0();
extern "C" void func_08974A78(S1*);
extern "C" void* func_08974B84(S1* p0){ if (p0 == 0) { return 0; } func_089746C0(); if (p0->f4 == 0) { func_08974A78(p0); return 0; } return p0; }
