/* 0x0894E45C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" S1 D_08B6C970;
extern "C" int func_0894E45C(void){  return ((unsigned int)(D_08B6C970.f4 & 0x10) >> 4); }
