/* 0x088F2840 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; int f8; };
extern "C" S1* func_088E1994(int);
extern "C" int func_088EFFC0(int, int, int, int, int, int, int);
extern "C" int func_088F00D8(int);
extern "C" int func_088E19DC(int);
extern "C" int func_088F28C0(S1*);
extern "C" void* func_088F2840(int p0){ S1* r0 = func_088E1994(0xC); if (r0 == 0) { return r0; } int r1 = func_088EFFC0(p0, 0, 0, -1, 0, 0, 0); r0->f0 = r1; int r2 = func_088F00D8(r1); r0->f8 = r2; int r3 = func_088E19DC((r2 << 3)); r0->f4 = r3; func_088F28C0(r0); return r0; }
