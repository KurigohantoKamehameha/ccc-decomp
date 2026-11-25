/* 0x08813B90 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xAB]; unsigned char fAB; unsigned char fAC; unsigned char fAD; };
extern "C" int func_088E1B34(S1*, int);
extern "C" void func_08813B90(S1* p0, int p1){ if (p0 == 0) { return; } p0->fAB = 0; p0->fAC = 0; p0->fAD = 0; if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0, (p1 & 0x1)); return; }
