/* 0x089A329C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_088E19DC(int, int);
extern "C" int func_089A329C(S1* p0, int p1){ if (p1 == 0) { return 0; } if (p0->f0 != 0) { return 0; } p0->f4 = p1; int r0 = func_088E19DC((p1 << 2), p0->f0); p0->f0 = r0; return (r0 != 0); }
