/* 0x08946E0C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { float f0; float f4; float f8; };
extern "C" float func_08946E0C(S1* p0){  return (((p0->f0 * p0->f0) + (p0->f4 * p0->f4)) + (p0->f8 * p0->f8)); }
