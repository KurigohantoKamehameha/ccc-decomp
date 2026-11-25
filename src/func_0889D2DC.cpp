/* 0x0889D2DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_0898D2BC(void*, int, int);
extern "C" int func_0889D2DC(S1* p0){ p0->f0 = -1; int r0 = func_0898D2BC(((char*)p0 + 4), 0, 0x3C); return r0; }
