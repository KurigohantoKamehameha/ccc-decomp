/* 0x08805724 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x94]; unsigned char f94; };
extern "C" S1 D_08B5D290;
extern "C" unsigned char func_08805724(void){  return D_08B5D290.f94; }
