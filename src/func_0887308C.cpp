/* 0x0887308C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x208]; int f208; };
extern "C" int func_0887308C(S1* p0){  return ((unsigned int)(p0->f208 ^ 0x4) < 1); }
