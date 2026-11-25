/* 0x088D5CD0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" int func_088D5D88();
extern "C" int func_088D5CD0(S1* p0){ int r0 = func_088D5D88(); p0->f34 = 0x1; return r0; }
