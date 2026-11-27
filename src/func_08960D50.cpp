/* 0x08960D50 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x15C]; int f15C; int f160; };
extern "C" int func_08960D50(S1* p0){ if (((p0->f160 - p0->f15C) / 0x260) != 0) { return p0->f15C; } return 0; }
