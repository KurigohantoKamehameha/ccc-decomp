#include "game/vec.h"

typedef struct O { char pad[0x200]; Vec3W v; char pad210[0x10]; int f220; char pad224[0x1D]; unsigned char f241; } O;
void LookAt_SetPointTarget(O *o, Vec3W *v)
{
    o->v = *v;
    o->f220 = 1;
    o->f241 = 1;
}
