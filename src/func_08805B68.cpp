/* 0x08805B68 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" S1 D_08B5D228;
extern "C" int func_08805B68(void){  return D_08B5D228.f28; }
