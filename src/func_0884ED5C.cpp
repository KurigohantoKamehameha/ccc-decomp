/* 0x0884ED5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x3E0]; int f3E0; };
extern "C" int func_08857B80(int);
extern "C" int func_08857BAC(int);
extern "C" int func_0884ED5C(S1* p0){ func_08857B80(p0->f3E0); int r1 = func_08857BAC(p0->f3E0); return r1; }
