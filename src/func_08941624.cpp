/* 0x08941624 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; int f20; int f24; int f28; int f2C; int f30; int f34; char pad38[0x8C]; float fC4; float fC8; float fCC; float fD0; short fD4; short fD6; short fD8; short fDA; char padDC[0x1]; unsigned char fDD; char padDE[0xE]; int fEC; };
extern "C" int func_08947A50(int, float);
extern "C" int func_0894D194(void*);
extern "C" int func_08941624(S1* p0){ p0->f4 = 0; p0->f8 = 0; p0->fC = 0; p0->f10 = 0; p0->f14 = 0; p0->f18 = 0; p0->f1C = 0; p0->f20 = 0; p0->f24 = 0; p0->f28 = 0; p0->f2C = 0; p0->f30 = 0; p0->f34 = 0; p0->fD4 = 0; p0->fD6 = 0; p0->fC4 = 0.0f; p0->fC8 = 0.0f; p0->fCC = 0.0f; p0->fD0 = 0.0f; p0->fD8 = -1; p0->fDA = -1; p0->fDD = 0; if (!(p0->fEC == 0)) { func_08947A50(p0->fEC, 0.0f); p0->fEC = 0; } int r1 = func_0894D194(((char*)p0 + 224)); return r1; }
