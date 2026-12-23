struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int sceVfpuMemcpy(int, int, int);
extern "C" int EffectModel_SetRotation(S1* p0, int p1){ int r0 = sceVfpuMemcpy((p0->f4 + 576), p1, 0x40); return r0; }
