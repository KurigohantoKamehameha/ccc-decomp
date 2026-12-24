#include "game/field_obj.h"

struct X { int flags; char p[0x140]; unsigned char modelAlpha; };

void FieldObj_UpdateFade(struct FieldObj *o){ float lo, step, v; struct X *x; if (o->fadeFrames <= 0 || o->fadeFrame >= o->fadeFrames) return; lo = o->alphaFrom; step = (o->alphaTo - lo) / (float)o->fadeFrames; o->fadeFrame++; o->alpha = lo + step * (float)o->fadeFrame; if (!((struct X **)o->vars)) return; x = *((struct X **)o->vars); if (!x) return; v = o->alpha * 255.0f; x->flags |= 0x40; x->modelAlpha = (int)v; }
