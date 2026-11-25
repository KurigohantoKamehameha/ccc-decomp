/* 0x0889DAA8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x36E0]; int f36E0; };
extern "C" int func_088A13BC(S1*, int);
extern "C" int func_088A100C(S1*, int);
extern "C" void func_0889DAA8(S1* p0){ if (!(p0->f36E0 > 0)) { if (!(p0->f36E0 < 0)) { func_088A100C(p0, p0->f36E0); return; } return; } if (!((p0->f36E0 < 2) == 0)) { func_088A13BC(p0, (p0->f36E0 < 2)); return; } return; }
