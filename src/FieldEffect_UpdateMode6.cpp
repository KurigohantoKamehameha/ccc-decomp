extern "C" int FieldEffect_PlaceOnBone(int, int);
extern "C" int FieldEffect_UpdateDistanceFade(float, int, int);

extern "C" int FieldEffect_UpdateMode6(int x, float *p)
{
    int b = 1;
    int a = FieldEffect_PlaceOnBone(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade(*p, x, 6);
    return a != 0 && b != 0;
}
