struct O { int a, b; char f8[0xC]; };
extern float g_EffectStep;
void *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int); void EmitterPosAnim_Interpolate(struct O *, void *, int, int, void *, float);
void EmitterPosAnim_Update(struct O *o, int k){ void *e = KeyAnim_Advance(o, k, 0x14, g_EffectStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x14); if (f == 0.0f) return; EmitterPosAnim_Interpolate(o, o->f8, k, 0x14, e, f); }
