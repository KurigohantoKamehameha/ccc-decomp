/* 0x089688E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_08805808(int);
extern "C" int func_08805734(int, int);
extern "C" void func_089688E8(S1* p0){ if ((p0->f8 & 0x1) == 0) { return; } int r0 = func_08805808(0); if (r0 != 0x83E) { return; } func_08805734(0x1B3, 0x1); return; }
