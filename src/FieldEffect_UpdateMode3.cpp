extern "C" int EffectBone_FollowActor(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);

extern "C" int FieldEffect_UpdateMode3(int x, float *p)
{
    int b = 1;
    int a = EffectBone_FollowActor(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade(*p, x, 3);
    return a != 0 && b != 0;
}
