#include "game/effect_bone_funcs.h"
#include "game/effect_funcs.h"

struct Mat {
    int m[16];
};

int EffectBone_Follow(void *target)
{
    int one = 1;
    if (target) {
        Mat copy;
        Mat result;
        EffectBone_GetMatrix((Mat4 *)&result, (BoneModel *)target);
        copy = result;
        Effect_SetMatrix((Effect *)target, &copy);
    }
    return one;
}
