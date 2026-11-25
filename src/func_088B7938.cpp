/* 0x088B7938 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x20]; int f20; int f24; };
extern "C" int func_0898D2BC(int, int, int);
extern "C" void func_088B7938(S1* p0){ if (p0->f20 == 0) { return; } func_0898D2BC(p0->f20, -1, (p0->f24 << 3)); return; }
