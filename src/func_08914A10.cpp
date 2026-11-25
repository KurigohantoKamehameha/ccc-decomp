/* 0x08914A10 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x598]; int f598; };
extern "C" int func_088E1B68(int);
extern "C" int func_088E1B34(S1*);
extern "C" void func_08914A10(S1* p0, int p1){ if (!(p0 == 0)) { if (!(p0->f598 == 0)) { func_088E1B68(p0->f598); p0->f598 = 0; } if (!((p1 & 0x1) == 0)) { func_088E1B34(p0); } } return; }
