/* 0x0882472C — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { int f0[1]; };
extern "C" S1 D_08A2838C;
extern "C" int func_08824664();
extern "C" int func_0882472C(void){ int r0 = func_08824664(); if (r0 == -1) { return 0; } return D_08A2838C.f0[r0]; }
