/* 0x0880A730 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xAD0]; unsigned char fAD0; };
extern "C" int func_0880A730(S1* p0){ if (p0->fAD0 != 0) { return 0; } return 0x1; }
