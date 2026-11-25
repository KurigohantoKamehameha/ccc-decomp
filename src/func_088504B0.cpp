/* 0x088504B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x42C]; int f42C; int f430; unsigned char f434; };
extern "C" void func_088504B0(S1* p0){ if (p0->f434 == 0) { return; } p0->f42C = 0; p0->f430 = 0; p0->f434 = 0; return; }
