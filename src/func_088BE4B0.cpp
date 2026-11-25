/* 0x088BE4B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0xD0]; int fD0; };
struct S2 { int f0; int f4; char pad8[0x1C]; int f24; char pad28[0x8]; int f30; };
extern "C" S2* func_08804A78(int, int, int);
extern "C" int func_088BE758(S1*, int, int);
extern "C" int func_088BFC2C(S1*, int, int);
extern "C" int func_088BE4B0(S1* p0){ S2* r0 = func_08804A78(p0->fD0, 0x1, 0); if (r0 == 0) { return 0; } int r1 = func_088BE758(p0, r0->f0, r0->f4); if (r1 != 0) { return 0; } int r2 = func_088BFC2C(p0, r0->f30, r0->f24); return r2; }
