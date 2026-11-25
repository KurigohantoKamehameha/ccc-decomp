/* 0x0881FE18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8CC]; int f8CC; };
extern "C" int func_08810448(int, int);
extern "C" void func_0881FE18(S1* p0){ if (p0->f8CC == 0) { return; } func_08810448(p0->f8CC, 0x3); p0->f8CC = 0; return; }
