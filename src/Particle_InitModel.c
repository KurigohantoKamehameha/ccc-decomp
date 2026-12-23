struct X { int a, b; int f8; };
struct O { char p[0xC8]; short fC8; short fCA; char q[0x1A4 - 0xCC]; void *f1A4; int f1A8; char r[0x23C - 0x1AC]; signed char f23C; };
struct X *EffectContext_GetEffect(void); void *EffectPack_CloneModel(int, int); void EffectModel_ClearVisible(void *); int func_08953544(int, int);
void Particle_InitModel(struct O *o){ int s; void *p; o->f23C |= 4; s = EffectContext_GetEffect()->f8; p = o->f1A4 = EffectPack_CloneModel(s, o->fC8); if (p) { EffectModel_ClearVisible(p); if (o->fCA >= 0) o->f1A8 = func_08953544(s, o->fC8); } }
