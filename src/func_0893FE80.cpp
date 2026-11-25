/* 0x0893FE80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_08947A50(int);
extern "C" void func_0893FE80(S1* p0){ if (!(p0->f0 == 0)) { func_08947A50(p0->f0); p0->f0 = 0; } if (!(p0 == 0)) { func_08947A50((int)p0); } return; }
