/* 0x08867DA4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { int f0; char pad4[0x14]; int f18; };
extern "C" int func_08866618(S1*, int);
extern "C" int func_08842C6C(S1*, int, int, int, int, int);
extern "C" int func_088665CC(int, int);
extern "C" int func_088FCF98(void*, int, void*);
extern "C" int func_08867DA4(S1* p0, int p1, int p2, int p3, int p4, int p5){ if (p2 < 0) { return 0; } int r0 = func_08866618(p0, p5); if (r0 != 0) { func_08842C6C(p0, p1, p2, p3, p4, 0); int r2 = func_088665CC(p1, p0->f18); if (r2 == 0) { return r0; } func_088FCF98(((char*)p0->f0 + 1008), 0, ((char*)p0 + 4464)); return r0; } return r0; }
