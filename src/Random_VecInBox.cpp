extern "C" int Random_VecHalf(int);
extern "C" int Vfpu_Vec3Mul(int, int, int);

extern "C" int Random_VecInBox(int p0, int p1)
{
    Random_VecHalf(p0);
    int r1 = Vfpu_Vec3Mul(p0, p0, p1);
    return r1;
}
