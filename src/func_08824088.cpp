/* 0x08824088 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xEF8]; int fEF8; int fEFC; int fF00; int fF04; };
extern "C" S1 D_08AF5E18;
extern "C" void func_08824088(void){ D_08AF5E18.fF00 = D_08AF5E18.fEF8; D_08AF5E18.fF04 = D_08AF5E18.fEFC; }
