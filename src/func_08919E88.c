typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct Mat4 { float m[16]; } Mat4;
extern Mat4 D_08B64E10;
extern float func_08919E6C(Mat4 *);
extern void sceVfpuMatrix4Inverse2(Mat4 *, float *, Mat4 *);
Mat4 func_08919E88(Mat4 *m)
{
    Vec4 det;
    Mat4 r;
    det.x = func_08919E6C(m);
    if (det.x == 0.0f)
        return D_08B64E10;
    sceVfpuMatrix4Inverse2(&r, &det.x, m);
    return r;
}
