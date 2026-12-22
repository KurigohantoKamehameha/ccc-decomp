typedef struct V3 { float x, y, z; } V3;
typedef struct __attribute__((aligned(16))) M4 { float m[16]; } M4;
typedef struct Q { char p[0x9C]; V3 v9C, vA8; } Q;
typedef struct O { char *k0, *k4; char p8[0x9C - 8]; float f9C; char pA0[0xD5 - 0xA0]; signed char d5; char pD6[2]; short d8; } O;
typedef struct G { char p0[8]; void *f8; char pC[0xF8 - 0xC]; void *fF8; } G;
    G *func_08944184(void); unsigned func_089560B4(char *); O *func_08943A2C(short); void func_08949A4C(Q *, V3 *, O *, void *, int); void Vfpu_Vec3Add(V3 *, V3 *, V3 *); void Vfpu_Vec3Sub(V3 *, V3 *, V3 *);
    void func_08940B9C(M4 *); void func_08940968(V3 *); void func_08946F6C(V3 *, V3 *, M4 *); void Vfpu_Mat4Identity(M4 *); void Vfpu_Mat4Mul(M4 *, M4 *, M4 *); float func_089469F0(float); void sceVfpuMatrix4RotY(M4 *, M4 *, float);
    void func_0893F9D4(void *, V3 *); int func_0893FA54(void *); void func_089440D4(V3 *, void *, int);
static __inline unsigned char Mode(O *o) { return ((unsigned)(o->d5 & 6)) >> 1; }
void func_08941E10(O *o, V3 *out, V3 *d, Q *q, V3 *src)
{
    G *g = func_08944184();
    unsigned m = func_089560B4(o->k4);
    switch (m) {
        case 0: case 12:
        *out = *src;
        break;
        case 6:
        if (q && !(o->d5 & 6)) {
            V3 t;
            if (Mode(func_08943A2C(o->d8))) {
                func_08949A4C(q, &t, o, g->f8, o->f9C <= 0.0f);
            } else {
                V3 *w = !(o->f9C <= 0.0f) ? &q->v9C : &q->vA8; t = *w;
            }
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
        case 11:
        out->x = src->x + 240.0f;
        out->y = src->y + 136.0f;
        out->z = src->z;
        break;
        case 16: {
            M4 a;
            V3 v;
            func_08940B9C(&a);
            func_08940968(&v);
            out->x = src->x;
            out->y = 0.0f;
            out->z = src->z;
            func_08946F6C(out, out, &a);
            out->x += v.x;
            out->y = src->y;
            out->z += v.z;
            break;
        }
        case 17: case 18:
        { int k = o->d5 & 6; if (k == 0) {
                M4 a, b, c;
                V3 v;
                Vfpu_Mat4Identity(&b);
                Vfpu_Mat4Identity(&a);
                func_08940B9C(&a);
                func_08940968(&v);
                sceVfpuMatrix4RotY(&b, &b, func_089469F0(180.0f));
                Vfpu_Mat4Mul(&c, &a, &b);
                func_08946F6C(out, src, &c);
                Vfpu_Vec3Add(out, &v, out);
            } else if (k == 2) {
                M4 a, b, c;
                Vfpu_Mat4Identity(&b);
                Vfpu_Mat4Identity(&a);
                func_08940B9C(&a);
                sceVfpuMatrix4RotY(&b, &b, func_089469F0(180.0f));
                Vfpu_Mat4Mul(&c, &a, &b);
                func_08946F6C(out, src, &c);
            } else {
                *out = *src;
            } }
        break;
        case 21:
        if (g->fF8 && !(o->d5 & 6)) {
            V3 t;
            func_0893F9D4(g->fF8, &t);
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
        case 22:
        if (g->fF8 && !(o->d5 & 6)) {
            V3 t;
            func_0893F9D4(g->fF8, &t);
            out->x = src->x + t.x;
            out->y = src->y;
            out->z = src->z + t.z;
        } else {
            *out = *src;
        }
        break;
        default:
        if (m >= 0x1A && m < 0x402) {
            if (func_0893FA54(g->fF8) && !(o->d5 & 6)) {
                V3 t;
                func_089440D4(&t, g->fF8, m - 0x1A);
                Vfpu_Vec3Add(out, &t, src);
            } else {
                *out = *src;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (d) {
        if (src->x != out->x || src->y != out->y || src->z != out->z) Vfpu_Vec3Sub(d, out, src);
        else *d = *out;
    }
}
