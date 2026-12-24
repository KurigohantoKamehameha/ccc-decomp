struct Vec3;
extern "C" int Random_VecHalf(int);
extern "C" int Vfpu_Vec3Mul(int, int, int);

extern "C" void Random_VecInBox(void *p0, Vec3 *p1)
{
    Random_VecHalf((int)p0);
    Vfpu_Vec3Mul((int)p0, (int)p0, (int)p1);
}
