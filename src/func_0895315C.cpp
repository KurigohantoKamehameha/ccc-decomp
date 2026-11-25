/* 0x0895315C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; int f8; int fC; int f10; int f14; char pad18[0x4]; short f1C; unsigned char f1E; unsigned char f1F; unsigned char f20; };
extern "C" int func_089530EC();
extern "C" int func_0895315C(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f8 = 0; p0->fC = 0; p0->f10 = 0; p0->f14 = 0; p0->f1C = 0; p0->f1E = 0; p0->f1F = 0; p0->f20 = 0; int r0 = func_089530EC(); return r0; }
