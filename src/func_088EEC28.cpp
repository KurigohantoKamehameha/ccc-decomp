/* 0x088EEC28 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x14]; int f14; int f18; int f1C; };
extern "C" char D_80019F[];
extern "C" int func_088E766C(int);
extern "C" int func_088EE444(int, int, int);
extern "C" int func_0899699C(int);
extern "C" int sceGuTexFunc(int, int);
extern "C" int sceGuDrawArray(int, void*, int, int, int);
extern "C" int sceGuEnable(int);
extern "C" int func_088EEC28(S1* p0){ int r0 = func_088E766C(p0->f14); func_088EE444(r0, p0->f18, p0->f14); if (!(r0 != 0)) { func_0899699C(0x9); } if (!(p0->f14 != 0x10000)) { sceGuTexFunc(0, 0); } sceGuDrawArray(0x4, (&D_80019F), 0x3, 0, p0->f1C); if (!(p0->f14 != 0x10000)) { sceGuTexFunc(0, 0x1); } if (!(r0 != 0)) { sceGuEnable(0x9); } return 0x1; }
