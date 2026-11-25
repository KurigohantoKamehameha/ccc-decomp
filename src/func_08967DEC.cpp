/* 0x08967DEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1F4]; int f1F4; };
extern "C" int func_08967DEC(S1* p0){  return (p0->f1F4 < 1); }
