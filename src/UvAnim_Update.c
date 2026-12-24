struct O { int a; char b0 : 2; char active : 1; char p[3]; float u; float v; };
extern float g_ParticleStep;
char *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int); void func_089986F8(float *, void *, void *, float);
void UvAnim_Update(struct O *o, int k){ char *e = KeyAnim_Advance(o, k, 0x10, g_ParticleStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x10); if (f == 0.0f) return; func_089986F8(&o->u, e + 8, e + 0x18, f); o->active = o->u != 0.0f || o->v != 0.0f; }
