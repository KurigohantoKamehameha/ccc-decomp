/* 0x0880B0E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8EC]; int f8EC; int f8F0; int f8F4; int f8F8; int f8FC; int f900; };
extern "C" void func_0880B0E8(S1* p0, int p1){ p0->f8EC = -1; p0->f8F4 = p1; p0->f8F8 = 0; p0->f8FC = 0; p0->f8F0 = 0; p0->f900 = 0; }
