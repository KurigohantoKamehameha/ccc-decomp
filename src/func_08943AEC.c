typedef struct M4 { float m[16]; } M4;
extern M4 D_08B6C790[4];
extern void Vfpu_Mat4Identity(M4 *);
extern float func_089469F0(float);
extern void func_08998D98(M4 *, float, M4 *);
extern void func_08998D3C(M4 *, float, M4 *);
void func_08943AEC(void)
{
    M4 *m = D_08B6C790;
    M4 *a, *b;
    Vfpu_Mat4Identity(&m[0]);
    Vfpu_Mat4Identity(&m[1]);
    a = &m[2];
    Vfpu_Mat4Identity(a);
    b = &m[3];
    Vfpu_Mat4Identity(b);
    func_08998D98(a, func_089469F0(-90.0f), a);
    func_08998D3C(b, func_089469F0(90.0f), b);
}
