#include "game/vec.h"

struct E { char p[20]; int f14; char q[8]; int f20, f24, f28; char *f2C; int f30, f34; char r[168 - 56]; int kind; char s[192 - 172]; float fC0; char t[213 - 196]; signed char fD5; unsigned short fD6; char u[222 - 216]; unsigned char fDE; };
struct P { E *e; Vec3 a, b, c; float f28; short f2C; unsigned char f2E; };
struct A { char p[128]; float q80[4]; Vec3 f90, f9C; char r[12]; Vec3 fB4; int fC0[11], fEC[8], f10C[4], f11C[9], f140[12], f170[8], f190[7]; float f1AC, f1B0, f1B4, f1B8; float f1BC[32]; union { struct { signed char f23C, f23D; }; short both; }; char s[4]; short f242; int f244; };
extern "C" { float Random_FloatSigned(void); void sceVfpuMemset(void *, int, int); void TextureAnim_Init(void *, int); void ScaleAnim_Init(void *, int, int); void SpeedAnim_Init(void *, int); void ColorAnim_Init(void *, int); void ForceAnim_Init(void *, int); void RotAnim_Init(void *, char *); void OffsetAnim_Init(void *, int); void Particle_InitModel(A *, E *); void Particle_InitBurst(A *, E *); void Particle_InitTrail(A *, E *); void Vfpu_Mat4Identity(Mat4A *); void sceVfpuMatrix4RotX(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotZ(Mat4A *, Mat4A *, float); void sceVfpuQuaternionFromMatrix(void *, Mat4A *); unsigned short func_08956144(char *); int func_08956138(char *); void Particle_UpdateRotation(A *, int, int); }
extern "C" bool Particle_Setup(A *o, P *p)
{
    E *e = p->e;
    Mat4A m;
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
    if (e->fDE) o->f1B0 += Random_FloatSigned() * 0.01f * e->fDE;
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
    TextureAnim_Init(o->fC0, e->f14);
    ScaleAnim_Init(o->fEC, e->f20, each);
    SpeedAnim_Init(o->f10C, e->f24);
    ColorAnim_Init(o->f140, e->f28);
    ForceAnim_Init(o->f170, e->f30);
    RotAnim_Init(o->f11C, e->f2C);
    OffsetAnim_Init(o->f190, e->f34);
    switch (e->kind) {
    case 2: Particle_InitModel(o, e); break;
    case 4: Particle_InitBurst(o, e); break;
    case 5: Particle_InitTrail(o, e); break;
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
    Particle_UpdateRotation(o, n, r);
    return true;
}
