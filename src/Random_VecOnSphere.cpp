struct Mat4A;
extern "C" int Random_VecHalf(int);
extern "C" int Vfpu_Vec3Normalize(int, int);
extern "C" int Vfpu_Vec3Scale(int, int, float);

extern "C" void Random_VecOnSphere(Mat4A *p0, float x0)
{
    Random_VecHalf((int)p0);
    Vfpu_Vec3Normalize((int)p0, (int)p0);
    Vfpu_Vec3Scale((int)p0, (int)p0, x0);
}
