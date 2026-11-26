/* 0x08973E54 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x18]; int f18; char pad1C[0x20]; int f3C; };
extern "C" S1* func_08974404();
extern "C" int func_0898363C(void*);
extern "C" int func_08973E54(void){ S1* r0 = func_08974404(); if (r0 == 0) { return 0; } if (r0->f18 == 4) { int r1 = func_0898363C(((char*)r0->f3C + 72)); return r1; } return 0; }
