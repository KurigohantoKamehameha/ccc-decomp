struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int sceVfpuMemcpy(int, int, int);
extern "C" int EffectModel_SetPosition(S1* p0, int p1){ int r0 = sceVfpuMemcpy((p0->f4 + 640), p1, 0xC); return r0; }
