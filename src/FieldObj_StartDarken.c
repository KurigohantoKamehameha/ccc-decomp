#include "game/field_obj.h"

struct Q { char p[0x1E0]; int color; };

extern int D_08A29648;
void FieldObj_SetModelColor(struct FieldObj *, int);
void FieldObj_StartDarken(struct FieldObj *o, int a){ if (((struct Q **)o->vars) && *((struct Q **)o->vars)) { struct Q *q = *((struct Q **)o->vars); if (!a) { FieldObj_SetModelColor(o, D_08A29648); return; } o->colorTime = 0; o->colorDuration = a; o->colorFrom = q->color; o->colorTo = D_08A29648; } }
