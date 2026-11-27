/* 0x089A1FF8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S2;
struct S1 { int f0; };
struct S2 { int f0; };
extern "C" S2* func_089A20E0(int, int, int);
extern "C" int func_089A1FF8(int p0, S1* p1, int p2, int p3){ S2* r0 = func_089A20E0(p0, p2, p3); if (r0 == 0) { return 0; } r0->f0 = p1->f0; return 0x1; }
