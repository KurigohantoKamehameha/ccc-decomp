#include "game/vec.h"

extern "C" { void *memcpy(void *, const void *, unsigned); void *memset(void *, int, unsigned); void Vfpu_Mat4Identity(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *); void func_08998CAC(Mat4A *, Mat4A *, Vec4A *); void sceVfpuMatrix4RotX(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotZ(Mat4A *, Mat4A *, float); }
struct Row { float a; int b, c, d, e; unsigned f14; };
struct Tr { float a, b; int p[6]; };
struct Sc { float a, b; int p[2]; unsigned fl; int q[2]; };
struct It { unsigned flags; int f4; char p8[12]; int f14; char p18[8]; int f20; int f24, f28, f2C, f30; Tr tr[3]; Sc sc[3]; Sc ro[3]; Row rows[3]; int f184; char p188[24]; Mat4A mat; };
struct Kf { int f0; float f4, f8, fC, f10, f14, f18, f1C; int f20, f24, f28, f2C, f30; };
struct Ly { int f0; char p4[76]; Kf *f50; char p54[48]; int n; It *it; char p8c[4]; Mat4A f90; };
inline void Scale(Mat4A *o, Mat4A *a, Vec4A *v) { Mat4A q; Vfpu_Mat4Identity(&q); q.m[0] = v->x; q.m[5] = v->y; q.m[10] = v->z; Vfpu_Mat4Mul(o, a, &q); }
extern "C" int Layout_GetPartOffset(Ly *, int, It *, float *, float *, float *);
extern "C" void RenderTask_BuildMatrix(Ly *l, int i, It *it, Mat4A *par)
{
    Vec4A v;
    Mat4A m;
    float r[3], s[3], t[3];
    int k;
    Vfpu_Mat4Identity(&m);
    for (k = 0; k < 3; k++) {
        r[k] = it->tr[k].a;
        s[k] = it->sc[k].a / 100.0f;
        t[k] = it->ro[k].a;
    }
    if ((it->f20 & 0xFFFF) == 8) {
        it->flags &= ~0x100;
        if (!Layout_GetPartOffset(l, i, it, r, s, t)) return;
        it->flags |= 0x100;
    }
    for (k = 0; k < 3; k++) {
        Row *w = &it->rows[k];
        int fl = w->f14;
        for (int j = 0; j < 3; j++, fl >>= 1) {
            if (!(fl & 1)) continue;
            switch (j) {
            case 0: r[k] += w->a; break;
            case 1: s[k] += w->a / 100.0f; break;
            case 2: t[k] += w->a; break;
            }
        }
    }
    if (it->ro[1].fl & 0x80000000) sceVfpuMatrix4RotY(&m, &m, t[1] * 0.017453292f);
    if (it->ro[0].fl & 0x80000000) sceVfpuMatrix4RotX(&m, &m, t[0] * 0.017453292f);
    if (it->ro[2].fl & 0x80000000) sceVfpuMatrix4RotZ(&m, &m, t[2] * 0.017453292f);
    if ((it->sc[0].fl | it->sc[1].fl | it->sc[2].fl) & 0x80000000) {
        v.x = s[0]; v.y = s[1]; v.z = s[2]; v.w = 1.0f;
        Scale(&m, &m, &v);
    }
    v.x = r[0]; v.y = r[1]; v.z = r[2]; v.w = 1.0f;
    func_08998CAC(&m, &m, &v);
    if (par) {
        Mat4A c;
        memcpy(&c, par, 0x40);
        Vfpu_Mat4Mul(&m, &m, &c);
    }
    if (it->f14 != -1) {
        Mat4A c;
        It *p = &l->it[it->f14];
        memcpy(&c, &p->mat, 0x40);
        Vfpu_Mat4Mul(&m, &c, &m);
    } else if ((l->f0 & 4) && !(it->flags & 0x40)) {
        Mat4A c;
        memcpy(&c, &l->f90, 0x40);
        Vfpu_Mat4Mul(&m, &c, &m);
    }
    memcpy(&it->mat, &m, 0x40);
    it->tr[0].b = it->mat.m[12];
    it->tr[1].b = it->mat.m[13];
    it->tr[2].b = it->mat.m[14];
    it->sc[0].b = s[0];
    it->sc[1].b = s[1];
    it->sc[2].b = s[2];
}