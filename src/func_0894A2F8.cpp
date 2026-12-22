#ifdef __cplusplus
extern "C" {
#endif
typedef struct Vec { float x, y, z; } Vec;
typedef struct Vec4 { float x, y, z; } Vec4;
typedef struct __attribute__((aligned(16))) Mat { float m[12]; float x, y, z, w; } Mat;
typedef struct Spr { int r, g, b, a; float x, y, z, u, v; } Spr;
typedef struct Node { char pad0[0x30]; float x, y, z; char pad3C[0x98]; signed char flags; } Node;
typedef struct Obj { char pad0[0x100]; float v, u; char pad108[0x58]; unsigned char r, g, b, a; char pad164[0xDA]; short id; } Obj;
Node *func_0894D86C(int);
void Vfpu_Mat4Identity(Mat *);
Mat *func_089407B4(Mat *);
void Vfpu_Mat4Mul(Mat *, Mat *, Mat *);
Mat *func_08940710(Mat *);
void func_08946EA0(Vec4 *, Vec4 *, Mat *);
void Vfpu_Vec3Scale(Vec4 *, Vec4 *, float);
void func_0894F74C(Spr *);
void func_0894A2F8(Obj *o, Node *n) {
    Spr d;
    float x = 0.0f, y = x, z = y;
    if (o && n) {
        Node *p = func_0894D86C(o->id);
        if (!(n->flags & 0x10)) {
            Mat a, m, b;
            Vec4 v;
            float s;
            Vfpu_Mat4Identity(&m);
            m.x = p->x; m.y = p->y; m.z = p->z;
            Vfpu_Mat4Mul(&m, func_089407B4(&b), &m);
            v.x = m.x; v.y = m.y; v.z = m.z;
            if (!(v.z < 0.0f)) return;
            s = 1.0f / -v.z;
            func_08946EA0(&v, &v, func_08940710(&a));
            Vfpu_Vec3Scale(&v, &v, s);
            x = (v.x * 0.5f + 0.5f) * 480.0f;
            y = (v.y * -0.5f + 0.5f) * 272.0f;
            z = (v.z + 1.0f) * 16777215.0f;
        } else { x = p->x; y = p->y; z = p->z; }
    }
    {
        { int r = o->r, g = o->g, b = o->b, a = o->a; float v = o->v, u = o->u; d.r = r; d.g = g; d.b = b; d.a = a; d.x = x; d.y = y; d.z = z; d.v = v; d.u = u; }
        func_0894F74C(&d);
    }
}
#ifdef __cplusplus
}
#endif
