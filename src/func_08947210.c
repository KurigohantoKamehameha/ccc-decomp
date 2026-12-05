typedef struct Mat4 { float m[16]; } Mat4;
void Vfpu_Mat4Identity(Mat4 *);
void Vfpu_Mat4Mul(Mat4 *, Mat4 *, Mat4 *);
void sceVfpuMatrix4RotX(Mat4 *, float, Mat4 *);
void sceVfpuMatrix4RotY(Mat4 *, float, Mat4 *);
void sceVfpuMatrix4RotZ(Mat4 *, float, Mat4 *);
void func_08947210(Mat4 *out, Mat4 *b, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    sceVfpuMatrix4RotX(&r, x, &r);
    sceVfpuMatrix4RotY(&r, y, &r);
    sceVfpuMatrix4RotZ(&r, z, &r);
    Vfpu_Mat4Mul(b, b, &r);
    *out = *b;
}
