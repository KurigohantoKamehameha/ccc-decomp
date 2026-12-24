struct Mat {
    int m[16];
};

extern "C" void EffectBone_GetMatrix(Mat *, void *);
extern "C" void Effect_SetMatrix(void *, Mat *);

extern "C" int EffectBone_Follow(void *target)
{
    int one = 1;
    if (target) {
        Mat copy;
        Mat result;
        EffectBone_GetMatrix(&result, target);
        copy = result;
        Effect_SetMatrix(target, &copy);
    }
    return one;
}
