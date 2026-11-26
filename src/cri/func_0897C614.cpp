/* 0x0897C614 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x38]; int f38; char pad3C[0x10]; int f4C; };
extern "C" int D_08A2B7E8;
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" void* func_0897C614(S1* p0){ func_0898D2BC(p0, 0, 128); p0->f38 = 0; p0->f4C = D_08A2B7E8; return p0; }
