#include "game/bone_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
unsigned int Bone_LoadPositionOrZero(void *param_1, int param_2, int param_3)
{
    Vfpu_Vec3Set(param_1, 0.0, 0.0, 0.0);
    Bone_LoadPosition((int)param_1, param_2, param_3);
    return 1;
}
}
