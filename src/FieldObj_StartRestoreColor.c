struct Q { char p[0x1E0]; int f1E0; };
struct O { char p[0x4C]; struct Q **f4C; char q[0x1E4 - 0x50]; int f1E4; int f1E8; int f1EC; int f1F0; int f1F4; };
void FieldObj_SetModelColor(struct O *, int);
void FieldObj_StartRestoreColor(struct O *o, int a){ if (o->f4C && *o->f4C) { struct Q *q = *o->f4C; if (!a) { FieldObj_SetModelColor(o, o->f1F4); return; } o->f1EC = 0; o->f1F0 = a; o->f1E4 = q->f1E0; o->f1E8 = o->f1F4; } }
