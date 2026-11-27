/* 0x08918028 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_08916E4C(int, void*);
extern "C" int func_08918028(S1* p0){ int l0; func_08916E4C(p0->fC, (&l0)); return ((l0 & 0x10) != 0); }
