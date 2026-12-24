extern "C" int Vfpu_Mat4Determinant(int, int, int, int);

extern "C" int Mat4_Determinant(int a, int b, int c, int d)
{
    return Vfpu_Mat4Determinant(a, b, c, d);
}
