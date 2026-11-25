/* 0x088BB204 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1 D_08B64380;
extern "C" int func_088BBB48(int, int);
extern "C" int func_088BB204(int p0){ if ((((unsigned int)D_08B64380.f54 < 1) & 0xFF) == 0) { return 0; } func_088BBB48(p0, (((unsigned int)D_08B64380.f54 < 1) & 0xFF)); return 0x1; }
