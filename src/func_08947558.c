typedef struct Mat4 { float m[16]; } Mat4;
void Vfpu_Mat4Identity(Mat4 *);
void Vfpu_Mat4Mul(Mat4 *, Mat4 *, Mat4 *);
void func_08998D98(Mat4 *, float, Mat4 *);
void func_08998D3C(Mat4 *, float, Mat4 *);
void func_08998CE0(Mat4 *, float, Mat4 *);
void func_08947558(Mat4 *out, Mat4 *b, float x, float y, float z)
{
    Mat4 r;
    Vfpu_Mat4Identity(&r);
    func_08998D3C(&r, y, &r);
    func_08998CE0(&r, z, &r);
    func_08998D98(&r, x, &r);
    Vfpu_Mat4Mul(b, b, &r);
    *out = *b;
}
