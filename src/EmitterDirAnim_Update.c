#include "game/key_anim.h"

extern float g_EffectStep;
void *KeyAnim_Advance(struct DirKeyAnim *, int, int, float); float KeyAnim_GetRatio(struct DirKeyAnim *, int, int); void EmitterDirAnim_Interpolate(struct DirKeyAnim *, void *, void *, int, int, void *, float);
void EmitterDirAnim_Update(struct DirKeyAnim *o, int k){ void *e = KeyAnim_Advance(o, k, 0x20, g_EffectStep); float f; if (!e) return; f = KeyAnim_GetRatio(o, k, 0x20); if (f == 0.0f) return; EmitterDirAnim_Interpolate(o, ((char *)&o->f8), ((char *)&o->rotation), k, 0x20, e, f); }
