typedef struct Vec3 { float x; float y; float z; float w; } Vec3;
typedef struct Mtx { float m[16]; } Mtx;
typedef struct Obj { char pad0[0x30]; float x; float y; float z; } Obj;
void func_089407B4(Mtx *m);
void func_08998788(Vec3 *v, float x, float y, float z);
void func_08946EA0(Vec3 *out, Vec3 *in, Mtx *m);
int func_08948EB8(int a, int b, Obj *o, float *depth)
{
    Vec3 v;
    Mtx m;
    func_089407B4(&m);
    func_08998788(&v, o->x, o->y, o->z);
    func_08946EA0(&v, &v, &m);
    if (depth != 0)
        *depth = v.z;
    return 1;
}
