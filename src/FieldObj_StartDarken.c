#include "game/field_obj.h"

struct Q { char p[0x1E0]; int f1E0; };

extern int D_08A29648;
void FieldObj_SetModelColor(struct FieldObj *, int);
void FieldObj_StartDarken(struct FieldObj *o, int a){ if (((struct Q **)o->f4C) && *((struct Q **)o->f4C)) { struct Q *q = *((struct Q **)o->f4C); if (!a) { FieldObj_SetModelColor(o, D_08A29648); return; } o->f1EC = 0; o->f1F0 = a; o->f1E4 = q->f1E0; o->f1E8 = D_08A29648; } }
