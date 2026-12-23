struct Matrix {
    int elements[16];
};

struct Target {
    char pad[0x90];
    short state;
    char gap[0x62];
    unsigned short flags;
};

extern "C" void EffectBone_GetTranslation(Matrix *matrix, Target *target);
extern "C" void Effect_SetMatrix(Target *target, Matrix *matrix);

extern "C" int EffectBone_Place(Target *target)
{
    int one = 1;
    if (target && !(target->flags & 1)) {
        Matrix copy;
        Matrix result;
        EffectBone_GetTranslation(&result, target);
        copy = result;
        Effect_SetMatrix(target, &copy);

        short state = target->state;
        target->state = state | 0x40;
        unsigned short flags = target->flags;
        target->flags = flags | 1;
    }
    return one;
}
