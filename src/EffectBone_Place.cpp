#include "game/effect_bone_funcs.h"
#include "game/effect_funcs.h"

struct Matrix {
    int elements[16];
};

struct Target {
    char pad[0x90];
    short state;
    char gap[0x62];
    unsigned short flags;
};

int EffectBone_Place(Target *target)
{
    int one = 1;
    if (target && !(target->flags & 1)) {
        Matrix copy;
        Matrix result;
        EffectBone_GetTranslation((Mat4 *)&result, (BoneModel *)target);
        copy = result;
        Effect_SetMatrix((Effect *)target, &copy);

        short state = target->state;
        target->state = state | 0x40;
        unsigned short flags = target->flags;
        target->flags = flags | 1;
    }
    return one;
}
