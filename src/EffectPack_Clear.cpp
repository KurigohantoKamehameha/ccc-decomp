struct S1;
struct S1 { int f0; int f4; int f8; int fC; int f10; int f14; char pad18[0x4]; short f1C; unsigned char f1E; unsigned char f1F; unsigned char f20; };
extern "C" int EffectTexture_ClearCurrent();
extern "C" int EffectPack_Clear(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f8 = 0; p0->fC = 0; p0->f10 = 0; p0->f14 = 0; p0->f1C = 0; p0->f1E = 0; p0->f1F = 0; p0->f20 = 0; int r0 = EffectTexture_ClearCurrent(); return r0; }
