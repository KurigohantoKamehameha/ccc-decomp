extern "C" int sceVfpuMatrix4RotY(int, int);

extern "C" int Mat4_RotateY(int p0)
{
    int r0 = sceVfpuMatrix4RotY(p0, p0);
    return r0;
}
