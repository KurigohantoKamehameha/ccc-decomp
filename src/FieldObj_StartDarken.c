#include "game/field_obj.h"

struct Q { char p[0x1E0]; int f1E0; };

extern int D_08A29648;
void FieldObj_SetModelColor(struct FieldObj *, int);
void FieldObj_StartDarken(struct FieldObj *o, int a){ if (((struct Q **)o->modelInstance) && *((struct Q **)o->modelInstance)) { struct Q *q = *((struct Q **)o->modelInstance); if (!a) { FieldObj_SetModelColor(o, D_08A29648); return; } o->colorTime = 0; o->colorDuration = a; o->colorFrom = q->f1E0; o->colorTo = D_08A29648; } }
