struct O { int a, b; char f8[0xC]; char f14[0xC]; };
extern float g_EffectStep;
void *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int); void EmitterDirAnim_Interpolate(struct O *, void *, void *, int, int, void *, float);
void EmitterDirAnim_Update(struct O *o, int k){ void *e = KeyAnim_Advance(o, k, 0x20, g_EffectStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x20); if (f == 0.0f) return; EmitterDirAnim_Interpolate(o, o->f8, o->f14, k, 0x20, e, f); }
