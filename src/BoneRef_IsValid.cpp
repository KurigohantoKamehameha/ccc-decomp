#include "game/bone_ref_funcs.h"

struct S1;

struct S1 {
    int model;
};

int BoneRef_IsValid(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0 == 0) {
        return 0;
    }
    if (p0->model == 0) {
        return 0;
    }
    return 0x1;
}
