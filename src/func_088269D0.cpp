/* 0x088269D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC]; int fC; char pad10[0x1B7C]; int f1B8C; int f1B90; };
extern "C" int func_08829348(S1*, int, int, int);
extern "C" int func_08827D2C(S1*, int);
extern "C" int func_08827DC8(S1*, int, int);
extern "C" void func_088269D0(S1* p0, int p1){ if (p0->fC == 0) { return; } if (p0->fC == 0x1) { return; } p0->f1B90 = p1; func_08829348(p0, 0x1, p0->f1B8C, 0x1); func_08827D2C(p0, 0); func_08827DC8(p0, 0x1, 0); return; }
