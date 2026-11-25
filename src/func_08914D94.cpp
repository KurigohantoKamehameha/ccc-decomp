/* 0x08914D94 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x558]; unsigned char f558; };
extern "C" void func_08914D94(S1* p0, int p1){ p0->f558 = (p1 & 0xFFFF); }
