/* 0x088B69F4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { char pad0[0xC]; int fC; int f10; int f14; char pad18[0x4]; int f1C; int f20; char pad24[0x2C]; unsigned char f50; };
extern "C" int func_088B9B28(S1*, int);
extern "C" int func_08988760(int, int, int, int, int, int);
extern "C" int func_088B9AD8(S1*);
extern "C" int func_088B69F4(S1* p0){ if (!(p0->f50 != 0)) { func_088B9B28(p0, p0->fC); } p0->f14 = -1; p0->f10 = -1; p0->fC = -1; if (!(p0->f20 == 0)) { func_08988760(p0->f20, -1, 0x8, 0, 0x1, 0); p0->f20 = 0; } if (!(p0->f1C == 0)) { func_08988760(p0->f1C, -1, 0x30, 0, 0x1, 0); p0->f1C = 0; } int r3 = func_088B9AD8(p0); return r3; }
