struct Mat4;
extern "C" int Vfpu_Mat4Determinant(int, int, int, int);

extern "C" int Mat4_Determinant(Mat4 *a, int b, int c, int d)
{
    return Vfpu_Mat4Determinant((int)a, b, c, d);
}
