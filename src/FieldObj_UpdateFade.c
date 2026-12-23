#include "game/field_obj.h"

struct X { int f0; char p[0x140]; unsigned char f144; };

void FieldObj_UpdateFade(struct FieldObj *o){ float lo, step, v; struct X *x; if (o->fadeFrames <= 0 || o->fadeFrame >= o->fadeFrames) return; lo = o->alphaFrom; step = (o->alphaTo - lo) / (float)o->fadeFrames; o->fadeFrame++; o->alpha = lo + step * (float)o->fadeFrame; if (!((struct X **)o->modelInstance)) return; x = *((struct X **)o->modelInstance); if (!x) return; v = o->alpha * 255.0f; x->f0 |= 0x40; x->f144 = (int)v; }
