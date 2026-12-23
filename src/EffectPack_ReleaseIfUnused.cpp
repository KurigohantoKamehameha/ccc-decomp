struct S1;
struct S1 { char pad0[0x18]; int f18; unsigned short f1C; };
extern "C" int EffectPack_Release(S1*, int);
extern "C" void EffectPack_ReleaseIfUnused(S1* p0){ if ((p0->f18 & 0x1) == 0) { return; } if (p0->f1C > 0) { return; } EffectPack_Release(p0, p0->f1C); return; }
