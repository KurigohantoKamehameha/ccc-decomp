/* 0x08810C38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x220]; int f220; char pad224[0x4]; int f228; char pad22C[0x15]; unsigned char f241; };
extern "C" void func_08810C38(S1* p0, int p1){ p0->f228 = p1; p0->f220 = 0x2; p0->f241 = 0x1; }
