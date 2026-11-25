/* 0x088071B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1 D_08AF5E18;
extern "C" int func_088071B8(void){  return D_08AF5E18.f54; }
