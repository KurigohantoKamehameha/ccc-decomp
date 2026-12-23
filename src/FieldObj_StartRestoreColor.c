#include "game/field_obj.h"

struct Q { char p[0x1E0]; int f1E0; };

void FieldObj_SetModelColor(struct FieldObj *, int);
void FieldObj_StartRestoreColor(struct FieldObj *o, int a){ if (((struct Q **)o->f4C) && *((struct Q **)o->f4C)) { struct Q *q = *((struct Q **)o->f4C); if (!a) { FieldObj_SetModelColor(o, o->f1F4); return; } o->f1EC = 0; o->f1F0 = a; o->f1E4 = q->f1E0; o->f1E8 = o->f1F4; } }
