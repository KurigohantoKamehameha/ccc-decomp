extern "C" int FieldEffect_MoveParticles(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);

extern "C" int FieldEffect_UpdateMode7(int x, float *p)
{
    int b = 1;
    int a = FieldEffect_MoveParticles(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade(*p, x, 7);
    return a != 0 && b != 0;
}
