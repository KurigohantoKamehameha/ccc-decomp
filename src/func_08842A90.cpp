/* 0x08842A90 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; int f10; char pad14[0x4]; int f18; char pad1C[0x15]; unsigned char f31; };
extern "C" int func_08842C6C(int, int, int, int, int, int);
extern "C" int func_08841760(int, int);
extern "C" void func_08842A90(int p0, S1* p1){ func_08842C6C(p0, p1->f10, p1->fC, p1->f8, p1->f31, 0); if (p1->f18 == -1) { return; } func_08841760(p0, p1->f18); return; }
