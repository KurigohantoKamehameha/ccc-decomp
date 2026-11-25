/* 0x08967D6C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1F4]; int f1F4; int f1F8; int f1FC; };
extern "C" void func_08967D6C(S1* p0){ p0->f1F8 = 0; p0->f1F4 = 0; p0->f1FC = 0; }
