extern "C" int Vfpu_Mat4Identity(int, int, int, int);

extern "C" int Mat4_Identity(int a, int b, int c, int d)
{
    return Vfpu_Mat4Identity(a, b, c, d);
}
