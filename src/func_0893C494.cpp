struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct __attribute__((aligned(16))) M { float m[16]; };
extern "C" { void *memcpy(void *, const void *, unsigned); void *memset(void *, int, unsigned); void Vfpu_Mat4Identity(M *); void Vfpu_Mat4Mul(M *, M *, M *); void func_08998CAC(M *, M *, V4 *); void sceVfpuMatrix4RotX(M *, M *, float); void sceVfpuMatrix4RotY(M *, M *, float); void sceVfpuMatrix4RotZ(M *, M *, float); }
struct Row { float a; int b, c, d, e; unsigned f14; };
struct It { unsigned flags; int f4; char p8[12]; int f14; char p18[8]; int f20; int f24, f28, f2C, f30; float f34, f38; char p3c[24]; float f54, f58; char p5c[24]; float f74, f78; char p7c[24]; float f94, f98; char p9c[8]; unsigned fA4; char pA8[8]; float fB0, fB4; char pB8[8]; unsigned fC0; char pC4[8]; float fCC, fD0; char pD4[8]; unsigned fDC; char pE0[8]; float fE8; char pEC[12]; unsigned fF8; char pFC[24]; unsigned f114; char p118[24]; unsigned f130; char p134[8]; Row rows[3]; int f184; char p188[24]; M mat; };
struct Kf { int f0; float f4, f8, fC, f10, f14, f18, f1C; int f20, f24, f28, f2C, f30; };
struct Ly { int f0; char p4[76]; Kf *f50; char p54[48]; int n; It *it; char p8c[4]; M f90; };
struct __attribute__((aligned(16))) V2 { float x, y; };
struct Cam { float scale; char p4[0xC]; V2 pos; };
struct Own { unsigned flags; int f4; char p8[20]; Ly *f1C; int f20; char *f24; char p28[16]; float f38; char p3c[28]; float f58; char p5c[28]; float f78; char p7c[292]; M mat; };
extern "C" { extern Cam *D_08A297A0; extern M D_08B69B80; void func_088E6D64(void *); void func_0891C1DC(Ly *, int, It *, M *); }
inline V2 Sub2(const V2 &a, const Cam *b) { V2 r; r.x = a.x - b->pos.x; r.y = a.y - b->pos.y; return r; }
extern "C" int func_0893C494(Ly *l, Own *o)
{
    Ly *s = o->f1C;
    if (o->f4 == -1) return 1;
    M a, b;
    Kf *kf = s->f50;
    char *mob = o->f24;
    M *mat = &o->mat;
    if (mob) {
        memcpy(&b, mat, 0x40);
        if (o->flags & 0x20) {
            V2 p;
            p.x = b.m[12];
            p.y = b.m[13];
            p = Sub2(p, D_08A297A0);
            b.m[12] = p.x;
            b.m[13] = p.y;
            if (D_08A297A0->scale != 1.0f) Vfpu_Mat4Mul(&b, &D_08B69B80, &b);
        }
        func_088E6D64(mob);
        memcpy(&a, mob + 0x40, 0x40);
        Vfpu_Mat4Mul(&a, &b, &a);
    } else {
        memcpy(&a, mat, 0x40);
    }
    for (int i = 0; i < s->n; i++) {
        It *it = &s->it[i];
        if (!(it->flags & 1)) continue;
        M *pm;
        if (it->f30 != -1) {
            It *par = &l->it[it->f30];
            pm = &par->mat;
            if (it->flags & 0x400) it->f4 = par->f4;
            if (kf) kf[i].f30 |= 0x10000;
        } else {
            pm = 0;
        }
        func_0891C1DC(s, i, it, pm);
        if (o->flags & 0x800) {
            M c;
            memcpy(&c, mat, 0x40);
            memcpy(&a, &it->mat, 0x40);
            Vfpu_Mat4Mul(&a, &c, &a);
            memcpy(&it->mat, &a, 0x40);
        }
        if (it->f30 != -1) {
            l->it[it->f30].f38 = a.m[12];
            l->it[it->f30].f58 = a.m[13];
            l->it[it->f30].f78 = a.m[14];
        }
    }
    o->f38 = a.m[12];
    o->f58 = a.m[13];
    o->f78 = a.m[14];
    return 1;
}