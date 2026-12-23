struct E { char p[8]; unsigned short f8; char q[2]; float fC; char r[8]; unsigned short f18; char s[2]; float f1C; };
struct O { int a, b; float f8; short fC; };
extern float g_EffectStep;
struct E *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int);
void EmitterRateAnim_Update(struct O *o, int k){ struct E *e = KeyAnim_Advance(o, k, 0x10, g_EffectStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x10); if (f == 0.0f) return; { float lo = e->f8; o->fC = (short)(((float)e->f18 - lo) * f + lo); } { float lo2 = e->fC; o->f8 = (e->f1C - lo2) * f + lo2; } }
