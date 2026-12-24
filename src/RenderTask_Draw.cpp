#include "game/tex_ref.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/mob_layout.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct __attribute__((aligned(16))) Mat {
    float m[12];
    Vec2W t;
} Mat;

typedef struct FMat {
    float m[12];
    float x, y, z, w;
} FMat;

typedef struct Sub {
    char p0[0x14];
    int flags;
} Sub;

typedef struct Tex {
    char p0[8];
    Sub *sub;
} Tex;

typedef struct Cam {
    float zoom;
    char p4[0xC];
    float x, y;
} Cam;

typedef struct Elem {
    int flags;
    int icon;
    int blend, flip, priority;
    char p14[0xC];
    int cb;
    char p24[0x14];
    float x;
    char p3C[0x1C];
    float y;
    char p5C[0x1C];
    float z;
    char p7C[0x108];

    union {
        int color;
        unsigned char c[4];
    } u;

    char p188[0x18];
    float mat[16];
} Elem;

extern int (*D_08A2A178[1])(MobLayout *, Elem *);
extern Cam *g_LayoutCamera;
extern Mat g_LayoutCameraMatrix;
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Mul(void *, const void *, const void *);
TexRef *TexBank_GetImage(int);
void Vfpu_Mat4TransformVec4(Vec4A *, void *, Vec4A *);
void Gfx_DrawTiledImage(TexColorVertex *, int, int, int, int, int, float, float);
void Gfx_DrawPoly(TexColorVertex *, int, int, int, int, int, float, float);

void RenderTask_Draw(MobLayout *mobLayout, Elem *e)
{
    int r = 0;
    if (e->cb != -1)
        r = D_08A2A178[e->cb & 0xFFFF](mobLayout, e);
    if (!r) {
        Vec4A v;
        Mat m;
        TexColorVertex vt[4];
        memcpy(&m, e->mat, 0x40);
        if (e->flags & 0x20) {
            Vec2W a, b, d, q;
            d.x = m.t.x - g_LayoutCamera->x;
            d.y = m.t.y - g_LayoutCamera->y;
            b = d;
            a = b;
            m.t.x = a.x;
            m.t.y = a.y;
            if (g_LayoutCamera->zoom != 1.0f)
                Vfpu_Mat4Mul(&m, &g_LayoutCameraMatrix, &m);
            e->x = m.t.x;
            e->y = m.t.y;
            e->z = ((FMat *)&m)->z;
        }
        if (e->u.c[3] && !(e->flags & 4)) {
            TexRef *img = TexBank_GetImage(e->icon);
            if (img) {
                int i;
                v.x = -(float)img->halfWidth;
                v.y = -(float)img->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &m, &v);
                vt[0].x = v.x;
                vt[0].y = v.y;
                vt[0].z = v.z;
                v.x = (float)img->halfWidth;
                v.y = -(float)img->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &m, &v);
                vt[1].x = v.x;
                vt[1].y = v.y;
                vt[1].z = v.z;
                v.x = -(float)img->halfWidth;
                v.y = (float)img->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &m, &v);
                vt[2].x = v.x;
                vt[2].y = v.y;
                vt[2].z = v.z;
                v.x = (float)img->halfWidth;
                v.y = (float)img->halfHeight;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4TransformVec4(&v, &m, &v);
                vt[3].x = v.x;
                vt[3].y = v.y;
                vt[3].z = v.z;
                for (i = 0; i < 4; i++)
                    vt[i].color = e->u.color;
                vt[0].u = 0.0f;
                vt[0].v = 0.0f;
                vt[1].u = img->width;
                vt[1].v = 0.0f;
                vt[2].u = 0.0f;
                vt[2].v = img->height;
                vt[3].u = img->width;
                vt[3].v = img->height;
                if (((Tex *)img->texture) && (((Tex *)img->texture)->sub->flags & 1))
                    Gfx_DrawTiledImage(vt, e->blend, e->flip, e->icon, mobLayout->layer, e->priority, 0.0f, 0.0f);
                else
                    Gfx_DrawPoly(vt, e->blend, e->flip, e->icon, mobLayout->layer, e->priority, 0.0f, 0.0f);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
