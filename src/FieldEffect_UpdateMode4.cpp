extern "C" int EffectBone_Follow(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);

extern "C" int FieldEffect_UpdateMode4(int x, float *p)
{
    int b = 1;
    int a = EffectBone_Follow(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade(*p, x, 4);
    return a != 0 && b != 0;
}
