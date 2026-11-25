/* 0x088D92F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { int f0; };
extern "C" int func_088D92F4(S1* p0){  return ((p0->f0 ^ 0x2) != 0); }
