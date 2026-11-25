/* 0x0880BBD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1BC0]; int f1BC0; };
extern "C" int func_0895B274(int);
extern "C" void func_0880BBD8(S1* p0){ if (p0->f1BC0 == 0) { return; } func_0895B274(p0->f1BC0); p0->f1BC0 = 0; return; }
