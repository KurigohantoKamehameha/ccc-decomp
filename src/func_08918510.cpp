/* 0x08918510 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x20]; int f20; };
extern "C" int func_08916E4C(int, void*);
extern "C" int func_08918510(S1* p0){ int l0; func_08916E4C(p0->f20, (&l0)); if ((l0 & 0x20) == 0) { return 0; } return 0x1; }
