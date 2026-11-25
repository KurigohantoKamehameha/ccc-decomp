/* 0x08944870 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" int func_08944870(S1* p0){  return ((unsigned int)(p0->f4 & 0x10) >> 4); }
