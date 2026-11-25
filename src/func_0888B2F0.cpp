/* 0x0888B2F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x36C]; int f36C; char pad370[0x8]; int f378; };
extern "C" void func_0888B2F0(S1* p0){ p0->f36C = 0; p0->f378 = -1; }
