struct O { int a; char b0 : 2; char b2 : 1; char p[3]; float f8; float fC; };
extern float g_ParticleStep;
char *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int); void func_089986F8(float *, void *, void *, float);
void UvAnim_Update(struct O *o, int k){ char *e = KeyAnim_Advance(o, k, 0x10, g_ParticleStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x10); if (f == 0.0f) return; func_089986F8(&o->f8, e + 8, e + 0x18, f); o->b2 = o->f8 != 0.0f || o->fC != 0.0f; }
