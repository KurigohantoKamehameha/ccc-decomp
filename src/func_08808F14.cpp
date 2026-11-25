/* 0x08808F14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x5D4]; int f5D4; };
extern "C" int func_08813128(void*);
extern "C" int func_08808F14(S1* p0){ p0->f5D4 = 0; int r0 = func_08813128(((char*)p0 + 1568)); return r0; }
