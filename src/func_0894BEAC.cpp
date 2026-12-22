struct V3 { float x, y, z; };
struct __attribute__((aligned(16))) M { float m[16]; };
struct E { char p[20]; int f14; char q[8]; int f20, f24, f28; char *f2C; int f30, f34; char r[168 - 56]; int kind; char s[192 - 172]; float fC0; char t[213 - 196]; signed char fD5; unsigned short fD6; char u[222 - 216]; unsigned char fDE; };
struct P { E *e; V3 a, b, c; float f28; short f2C; unsigned char f2E; };
struct A { char p[128]; float q80[4]; V3 f90, f9C; char r[12]; V3 fB4; int fC0[11], fEC[8], f10C[4], f11C[9], f140[12], f170[8], f190[7]; float f1AC, f1B0, f1B4, f1B8; float f1BC[32]; union { struct { signed char f23C, f23D; }; short both; }; char s[4]; short f242; int f244; };
extern "C" { float func_08946C70(void); void sceVfpuMemset(void *, int, int); void func_08944FD4(void *, int); void func_089451B4(void *, int, int); void func_0894558C(void *, int); void func_08945908(void *, int); void func_08946044(void *, int); void func_089467BC(void *, char *); void func_08946540(void *, int); void func_0894948C(A *, E *); void func_08949504(A *, E *); void func_0894955C(A *, E *); void Vfpu_Mat4Identity(M *); void sceVfpuMatrix4RotX(M *, M *, float); void sceVfpuMatrix4RotY(M *, M *, float); void sceVfpuMatrix4RotZ(M *, M *, float); void sceVfpuQuaternionFromMatrix(void *, M *); unsigned short func_08956144(char *); int func_08956138(char *); void func_0894A914(A *, int, int); }
extern "C" bool func_0894BEAC(A *o, P *p)
{
    E *e = p->e;
    M m;
    o->f1AC = 0.0f;
    o->both = 0;
    if (e->fD6) {
        o->f1B4 = e->fD6;
    } else {
        o->f1B4 = 0.0f;
        o->f23C |= 1;
    }
    bool b = !(e->fD5 & 6) && !(e->fC0 < 0.0f);
    o->f23C = (o->f23C & ~16) | ((b & 1) << 4);
    unsigned t = ((unsigned)(e->fD5 & 0x18) >> 3) & 3;
    o->f23D = (o->f23D & ~3) | t;
    o->f1B0 = 1.0f;
    if (e->fDE) o->f1B0 += func_08946C70() * 0.01f * e->fDE;
    o->f1B8 = 0.0f;
    o->f90 = p->a;
    o->f9C = p->b;
    o->fB4 = p->c;
    o->f242 = p->f2C;
    sceVfpuMemset(o->f1BC, 0, 0x80);
    o->f1BC[p->f2E] = p->f28;
    o->f23D |= 0x10;
    int each = 1;
    if (e->kind == 8) each = 0;
    func_08944FD4(o->fC0, e->f14);
    func_089451B4(o->fEC, e->f20, each);
    func_0894558C(o->f10C, e->f24);
    func_08945908(o->f140, e->f28);
    func_08946044(o->f170, e->f30);
    func_089467BC(o->f11C, e->f2C);
    func_08946540(o->f190, e->f34);
    switch (e->kind) {
    case 2: func_0894948C(o, e); break;
    case 4: func_08949504(o, e); break;
    case 5: func_0894955C(o, e); break;
    case 3: case 6: case 7: break;
    case -100: break;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, o->fB4.x);
    sceVfpuMatrix4RotY(&m, &m, o->fB4.y);
    sceVfpuMatrix4RotZ(&m, &m, o->fB4.z);
    sceVfpuQuaternionFromMatrix(o->q80, &m);
    int n = e->kind == 1 ? 4 : func_08956144(e->f2C);
    int r = func_08956138(e->f2C);
    o->f244 = r;
    func_0894A914(o, n, r);
    return true;
}
