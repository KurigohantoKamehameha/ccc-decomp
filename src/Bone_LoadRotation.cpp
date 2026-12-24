#include "game/bone_funcs.h"
#include "game/vfpu_funcs.h"

int Bone_LoadRotation(void *p0, int p1, int p2)
{
    Vfpu_Mat4Identity(p0);
    Bone_GetRotation((int *)p1, (float *)p0, p2);
    return 0x1;
}
