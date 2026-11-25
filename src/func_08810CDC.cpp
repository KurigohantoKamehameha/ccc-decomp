/* 0x08810CDC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x230]; float f230; };
extern "C" void func_08810CDC(S1* p0, float x0){ p0->f230 = (x0 * x0); }
