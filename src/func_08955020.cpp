/* 0x08955020 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; short f4; short f6; char pad8[0x40]; short f48; unsigned char f4A; unsigned char f4B; };
extern "C" int func_08999D20(void*, int, int);
extern "C" int func_08955020(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f6 = 0; p0->f48 = -1; p0->f4A = 0; p0->f4B = 0; int r0 = func_08999D20(((char*)p0 + 8), -1, 0x40); return r0; }
