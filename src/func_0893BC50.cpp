/* 0x0893BC50 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x1C]; S2* f1C; };
struct S2 { int f0; };
extern "C" int func_0893BC50(S1* p0){  return p0->f1C->f0; }
