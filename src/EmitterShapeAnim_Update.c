#include "game/vec.h"

struct O { int a, b; struct Vec3 f8; struct Vec3 f14; };
extern float g_EffectStep;
char *KeyAnim_Advance(struct O *, int, int, float); float KeyAnim_GetRatio(struct O *, int, int); void EmitterShapeAnim_Interpolate(struct O *, void *, int, int, void *, float); void func_089986F8(struct Vec3 *, void *, void *, float);
void EmitterShapeAnim_Update(struct O *o, int k){ char *e = KeyAnim_Advance(o, k, 0x1C, g_EffectStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x1C); if (f == 0.0f) return; EmitterShapeAnim_Interpolate(o, &o->f8, k, 0x1C, e, f); func_089986F8(&o->f14, e + 0x14, e + 0x30, f); }
