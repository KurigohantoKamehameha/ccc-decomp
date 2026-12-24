struct Mat4;
extern "C" int Vfpu_Mat4Identity(int, int, int, int);

extern "C" void Mat4_Identity(Mat4 *a, int b, int c, int d)
{
    Vfpu_Mat4Identity((int)a, b, c, d);
}
