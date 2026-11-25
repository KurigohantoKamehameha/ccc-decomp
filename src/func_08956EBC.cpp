/* 0x08956EBC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; unsigned char f4; };
extern "C" int func_08967520(int);
extern "C" int func_0896765C();
extern "C" int func_08956EBC(S1* p0){ int r0 = func_08967520(p0->f4); if (r0 == 0) { return 0; } func_0896765C(); return 0x1; }
