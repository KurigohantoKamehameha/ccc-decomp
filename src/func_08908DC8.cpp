/* 0x08908DC8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_08908C34(S1*);
extern "C" int memcpy(int, int, int);
extern "C" unsigned char func_08908DC8(S1* p0, int p1){ if (p1 == 0) { return 0; } int r0 = func_08908C34(p0); if (r0 != 0x1) { return 0; } memcpy(p1, p0->fC, 0x40); return 0x1; }
