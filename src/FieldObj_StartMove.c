#include "game/vec.h"

struct O { char p[0x170]; struct Vec3W f170; char q[0x200 - 0x180]; int f200; int f204; char r[8]; struct Vec3W f210; struct Vec3W f220; };
void FieldObj_StartMove(struct O *o, struct Vec3W *v, int x){ o->f210 = o->f170; o->f220 = *v; o->f200 = 0; o->f204 = x; }
