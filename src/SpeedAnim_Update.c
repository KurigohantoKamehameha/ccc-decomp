struct O { int a, b; float f8; float fC; };
extern float g_ParticleStep;
void *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int); void SpeedAnim_Interpolate(struct O *, float *, int, int, void *, float);
void SpeedAnim_Update(struct O *o, int k){ void *e = KeyAnim_Advance(o, k, 0xC, g_ParticleStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0xC); if (f == 0.0f) return; SpeedAnim_Interpolate(o, &o->fC, k, 0xC, e, f); o->fC *= o->f8; }
