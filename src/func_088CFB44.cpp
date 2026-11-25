/* 0x088CFB44 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" S1 D_08AF5E18;
extern "C" int func_08820CC8(int);
extern "C" int func_08813554(int);
extern "C" int func_088CFB44(void){ int r0 = func_08820CC8(D_08AF5E18.f8); if (r0 == 0) { return 0; } int r1 = func_08813554(r0); return r1; }
