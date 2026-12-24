#include "game/tex_ref.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/mob.h"
#include "game/mob_part.h"
#include "game/mob_layout.h"

struct Frame {
    int id;
    float x, y;
};

struct Cam {
    float scale;
    float f4[3];
    float x, y;
};

struct ImgC {
    char p[0x14];
    unsigned int flags;
};

struct ImgB {
    char p[8];
    ImgC *c;
};

extern "C" {
extern Cam *g_LayoutCamera;
extern Mat44A g_LayoutCameraMatrix;
int Layout_DrawPartA(MobLayout *, MobPart *, int, int, float, float);
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Translate(Mat44A *, Mat44A *, Vec4A *);
void Vfpu_Mat4TransformVec4(Vec4A *, Mat44A *, Vec4A *);
TexRef *TexBank_GetImage(int);
int Gfx_DrawPoly(float, float, TexColorVertex *, int, int, int, int, int);
int Gfx_DrawTriangle(float, float, TexColorVertex *, int, int, int, int, int);
}

inline Vec2WA ToCam(float x, float y)
{
    Vec2WA r;
    r.x = x - g_LayoutCamera->x;
    r.y = y - g_LayoutCamera->y;
    return r;
}

#define TOVIEW(E, M)                                                                                                   \
    if (E->flags & 0x20) {                                                                                             \
        Vec2WA d;                                                                                                      \
        d = ToCam(M.m[3][0], M.m[3][1]);                                                                               \
        M.m[3][0] = d.x;                                                                                               \
        M.m[3][1] = d.y;                                                                                               \
        if (g_LayoutCamera->scale != 1.0f)                                                                             \
            Vfpu_Mat4Mul(&M, &g_LayoutCameraMatrix, &M);                                                               \
        E->baseX = M.m[3][0];                                                                                          \
        E->baseY = M.m[3][1];                                                                                          \
        E->baseZ = M.m[3][2];                                                                                          \
    }
#define SPOS(k, i)                                                                                                     \
    v[k].x = out[i].x;                                                                                                 \
    v[k].y = out[i].y;
#define SUV(k, i)                                                                                                      \
    v[k].u = uv[i].x;                                                                                                  \
    v[k].v = uv[i].y;
#define PT(i, X, Y, U, V)                                                                                              \
    pos[i].x = X;                                                                                                      \
    pos[i].y = Y;                                                                                                      \
    pos[i].z = 0.0f;                                                                                                   \
    uv[i].x = U;                                                                                                       \
    uv[i].y = V;

int Layout_DrawPartA(MobLayout *mobLayout, MobPart *mobPart, int color, int no, float x, float y)
{
    Mat44A m, w, pm, r, q;
    if (mobPart->parent == -1)
        return 1;
    int *anim = mobPart->images;
    int k = mobPart->imageIndex * 3;
    k += 2;
    Frame *fr = (Frame *)&anim[k];
    int id = anim[k];
    memcpy(&m, ((Mat44A *)&mobPart->mtx), sizeof(Mat44A));
    TOVIEW(mobPart, m)
    MobPart *par = &((MobPart *)mobLayout->parts)[mobPart->parent];
    if (par) {
        memcpy(&pm, ((Mat44A *)&par->mtx), sizeof(Mat44A));
        TOVIEW(par, pm)
    } else {
        memcpy(&pm, ((Mat44A *)&mobPart->mtx), sizeof(Mat44A));
    }
    if (id != -1) {
        id = mobPart->frame >> 16 << 16 | (id & 0xFFFF);
        TexRef *img = TexBank_GetImage(id);
        if (img) {
            Vec4A uv[11];
            Vec4A pos[11];
            Vec4A out[11];
            Vec4A p, t;
            TexColorVertex v[4];
            int i;
            Vfpu_Mat4Identity(&r);
            t.x = 0.0f;
            t.y = fr->y + (float)par->childOffsetY;
            t.z = 0.0f;
            t.w = 1.0f;
            Vfpu_Mat4Translate(&r, &r, &t);
            Vfpu_Mat4Mul(&pm, &pm, &r);
            memcpy(&q, ((Mat44A *)&par->mtx), sizeof(Mat44A));
            if (g_LayoutCamera->scale != 1.0f)
                Vfpu_Mat4Mul(&q, &g_LayoutCameraMatrix, &q);
            q.m[3][0] = 0.0f;
            q.m[3][1] = 0.0f;
            p.x = fr->x;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4TransformVec4(&t, &q, &p);
            p.x = t.x;
            p.y = t.y;
            Vfpu_Mat4Identity(&w);
            t.x = 0.0f;
            t.y = fr->y;
            t.z = 0.0f;
            t.w = 1.0f;
            Vfpu_Mat4Translate(&w, &w, &t);
            Vfpu_Mat4Mul(&m, &m, &w);
            float th = (float)img->height;
            float tw = (float)img->width;
            float cx = (float)img->halfWidth;
            float cy = (float)img->halfHeight;
            float off = th * fr->y / th;
            PT(0, cx, -cy, tw, 0.0f)
            PT(1, 0.0f, -cy, tw * 0.5f, 0.0f)
            PT(2, -cx, -cy, 0.0f, 0.0f)
            PT(3, cx, -fr->y, tw, th * 0.5f - off)
            PT(4, 0.0f, -fr->y, tw * 0.5f, th * 0.5f - off)
            PT(5, -cx, -fr->y - 15.0f, 0.0f, th * 0.5f + th * 0.5f * pos[5].y / cy)
            PT(6, cx, -fr->y, tw, uv[3].y)
            PT(7, -cx, 15.0f - fr->y, 0.0f, th * 0.5f + th * 0.5f * pos[7].y / cy)
            PT(8, cx, cy, tw, th)
            PT(9, 0.0f, cy, tw * 0.5f, th)
            PT(10, -cx, cy, 0.0f, th)
            for (i = 0; i < 11; i++)
                pos[i].w = 1.0f;
            if (pos[5].y < pos[0].y)
                pos[5].y = pos[0].y;
            if (pos[7].y > pos[10].y)
                pos[7].y = pos[10].y;
            if (mobPart) {
                for (i = 0; i < 6; i++) {
                    Vfpu_Mat4TransformVec4(&t, &m, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
                for (i = 6; i < 11; i++) {
                    Vfpu_Mat4TransformVec4(&t, &pm, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
            } else {
                for (i = 0; i < 11; i++) {
                    Vfpu_Mat4TransformVec4(&t, &m, &pos[i]);
                    out[i].x = pos[i].x;
                    out[i].y = pos[i].y;
                }
            }
            for (i = 0; i < 4; i++) {
                v[i].z = 0.0f;
                v[i].color = color;
            }
            SPOS(0, 4)
            SPOS(1, 5) SPOS(2, 7) SUV(0, 4) SUV(1, 5) SUV(2, 7)
                Gfx_DrawTriangle(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
            SPOS(0, 3)
            SPOS(1, 4) SPOS(2, 6) SUV(0, 3) SUV(1, 4) SUV(2, 6)
                Gfx_DrawTriangle(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
            SPOS(0, 6)
            SPOS(1, 4) SPOS(2, 8) SPOS(3, 9) SUV(0, 6) SUV(1, 4) SUV(2, 8) SUV(3, 9)
                Gfx_DrawPoly(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
            SPOS(0, 4)
            SPOS(1, 7) SPOS(2, 9) SPOS(3, 10) SUV(0, 4) SUV(1, 7) SUV(2, 9) SUV(3, 10)
                Gfx_DrawPoly(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
            SPOS(0, 0)
            SPOS(1, 1) SPOS(2, 3) SPOS(3, 4) SUV(0, 0) SUV(1, 1) SUV(2, 3) SUV(3, 4)
                Gfx_DrawPoly(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
            SPOS(0, 1)
            SPOS(1, 2) SPOS(2, 4) SPOS(3, 5) SUV(0, 1) SUV(1, 2) SUV(2, 4) SUV(3, 5)
                Gfx_DrawPoly(x, y, v, mobPart->blend, mobPart->flip, id, mobLayout->layer, mobPart->priority);
        }
    }
    return 1;
}
