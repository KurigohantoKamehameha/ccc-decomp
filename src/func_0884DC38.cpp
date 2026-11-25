/* 0x0884DC38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xEC]; int fEC; };
extern "C" void func_0884DC38(S1* p0){ p0->fEC = (p0->fEC + 1); }
