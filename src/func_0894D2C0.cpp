/* 0x0894D2C0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { short f0; short f2; short f4; short f6; };
struct S2 { char pad0[0x240]; short f240; };
extern "C" S2* func_0894D820(int);
extern "C" void* func_0894D2C0(S1* p0){ if (p0->f6 < 0) { return 0; } S2* r0 = func_0894D820(p0->f6); p0->f0 = -1; p0->f2 = p0->f6; p0->f4 = r0->f240; return r0; }
