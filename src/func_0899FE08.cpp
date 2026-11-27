/* 0x0899FE08 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S2;
struct S1 { float f0; };
struct S2 { float f0; };
extern "C" float func_0899FE08(S1* p0, S2* p1){ if (!!(p0->f0 < p1->f0)) { return ((p0->f0 / p1->f0) * 100.0f); } return 100.0f; }
