#include "game/bone_funcs.h"

int Bone_LoadPosition(int p0, int p1, int p2)
{
    Bone_GetPosition((unsigned int *)p1, p0, p2, p0);
    return 0x1;
}
