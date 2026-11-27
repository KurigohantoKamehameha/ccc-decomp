/* 0x089A41EC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { short f0; short f2; int f4; };
extern "C" S1* func_089A41EC(S1* p0){ p0->f0 = -1; p0->f2 = -1; p0->f4 = -1; return p0; }
