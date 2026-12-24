struct Mat4;
extern "C" int sceVfpuMatrix4RotY(int, int);

extern "C" void Mat4_RotateY(Mat4 *p0, float arg1)
{
    sceVfpuMatrix4RotY((int)p0, (int)p0);
}
