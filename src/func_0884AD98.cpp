/* 0x0884AD98 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" char func_0899FFC8[];
extern "C" int func_0884AB3C();
extern "C" int func_08988760(int, int, int, void*, int, int);
extern "C" void func_0884AD98(S1* p0){ func_0884AB3C(); if (p0->f0 == 0) { return; } func_08988760(p0->f0, -1, 0x6C0, (&func_0899FFC8), 0x1, 0); p0->f0 = 0; return; }
