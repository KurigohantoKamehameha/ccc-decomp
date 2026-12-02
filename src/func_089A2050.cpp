/* 0x089A2050 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S2;
struct S1;
struct S2 { int f0; };
struct S1 { int f0; };
extern "C" S1* func_089A2128(int, int, int);
extern "C" int func_089A2050(int p0, S2* p1, int p2, int p3){ S1* r0 = func_089A2128(p0, p2, p3); if (r0 == 0) { return 0; } p1->f0 = r0->f0; return 0x1; }
