struct S1;
struct S1 { char pad0[0x1A4]; int f1A4; char pad1A8[0x96]; short f23E; };
extern "C" int ParticlePool_GetMatrix(int);
extern "C" int EffectModel_Draw(int);
extern "C" void Particle_DrawModel(S1* p0){ ParticlePool_GetMatrix(p0->f23E); if (p0->f1A4 == 0) { return; } EffectModel_Draw(p0->f1A4); return; }
