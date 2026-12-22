#ifdef __cplusplus
extern "C" {
#endif
typedef struct Vec4 { float x, y; int z, w; } Vec4;
typedef struct __attribute__((aligned(16))) FVec { float x, y, z, w; } FVec;
typedef struct __attribute__((aligned(16))) Mat { float m[12]; Vec4 t; } Mat;
typedef struct FMat { float m[12]; float x, y, z, w; } FMat;
typedef struct Vtx { float u, v; int color; float x, y, z; } Vtx;
typedef struct Sub { char p0[0x14]; int flags; } Sub;
typedef struct Tex { char p0[8]; Sub *sub; } Tex;
typedef struct Img { int f0; int tw, th; int w, h; Tex *tex; } Img;
typedef struct Cam { float zoom; char p4[0xC]; float x, y; } Cam;
typedef struct Elem { int flags; int icon; int f8, fC, f10; char p14[0xC]; int cb; char p24[0x14]; float x; char p3C[0x1C]; float y; char p5C[0x1C]; float z; char p7C[0x108]; union { int color; unsigned char c[4]; } u; char p188[0x18]; float mat[16]; } Elem;
typedef struct Ctx { char p0[0xD0]; int fD0; } Ctx;
extern int (*D_08A2A178[1])(Ctx *, Elem *);
extern Cam *D_08A297A0;
extern Mat D_08B69B80;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Mul(void *, const void *, const void *);
Img *TexBank_GetImage(int);
void func_08998BD4(FVec *, void *, FVec *);
void func_088E890C(Vtx *, int, int, int, int, int, float, float);
void Gfx_DrawPoly(Vtx *, int, int, int, int, int, float, float);
void func_0891C5B0(Ctx *c, Elem *e) {
    int r = 0;
    if (e->cb != -1) r = D_08A2A178[e->cb & 0xFFFF](c, e);
    if (!r) {
        FVec v;
        Mat m;
        Vtx vt[4];
        memcpy(&m, e->mat, 0x40);
        if (e->flags & 0x20) {
            Vec4 a, b, d, q; d.x = m.t.x - D_08A297A0->x; d.y = m.t.y - D_08A297A0->y; b = d; a = b; m.t.x = a.x; m.t.y = a.y;
            if (D_08A297A0->zoom != 1.0f) Vfpu_Mat4Mul(&m, &D_08B69B80, &m);
            e->x = m.t.x; e->y = m.t.y; e->z = ((FMat *)&m)->z;
        }
        if (e->u.c[3] && !(e->flags & 4)) {
            Img *img = TexBank_GetImage(e->icon);
            if (img) {
                int i;
                v.x = -(float)img->w; v.y = -(float)img->h; v.z = 0.0f; v.w = 1.0f; func_08998BD4(&v, &m, &v); vt[0].x = v.x; vt[0].y = v.y; vt[0].z = v.z;
                v.x = (float)img->w; v.y = -(float)img->h; v.z = 0.0f; v.w = 1.0f; func_08998BD4(&v, &m, &v); vt[1].x = v.x; vt[1].y = v.y; vt[1].z = v.z;
                v.x = -(float)img->w; v.y = (float)img->h; v.z = 0.0f; v.w = 1.0f; func_08998BD4(&v, &m, &v); vt[2].x = v.x; vt[2].y = v.y; vt[2].z = v.z;
                v.x = (float)img->w; v.y = (float)img->h; v.z = 0.0f; v.w = 1.0f; func_08998BD4(&v, &m, &v); vt[3].x = v.x; vt[3].y = v.y; vt[3].z = v.z;
                for (i = 0; i < 4; i++) vt[i].color = e->u.color;
                vt[0].u = 0.0f; vt[0].v = 0.0f;
                vt[1].u = img->tw; vt[1].v = 0.0f;
                vt[2].u = 0.0f; vt[2].v = img->th;
                vt[3].u = img->tw; vt[3].v = img->th;
                if (img->tex && (img->tex->sub->flags & 1)) func_088E890C(vt, e->f8, e->fC, e->icon, c->fD0, e->f10, 0.0f, 0.0f);
                else Gfx_DrawPoly(vt, e->f8, e->fC, e->icon, c->fD0, e->f10, 0.0f, 0.0f);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
