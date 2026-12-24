extern "C" int Random_VecHalf(int);
extern "C" int Vfpu_Vec3Normalize(int, int);
extern "C" int Vfpu_Vec3Scale(int, int, float);

extern "C" int Random_VecOnSphere(int p0, float x0)
{
    Random_VecHalf(p0);
    Vfpu_Vec3Normalize(p0, p0);
    int r2 = Vfpu_Vec3Scale(p0, p0, x0);
    return r2;
}
