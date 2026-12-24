#include "game/tex_ref.h"
#include "game/gfx_vertex.h"
#include "game/vec.h"

struct Frame { int id; float x, y; };
struct Ext { int f0, f4, f8; float sx, sy; int f14[6]; int tint; int flags; };
struct Entry { unsigned int flags; int tex; int a, b; int pri; int parent; int f18; int *anim; int f20; int f24; int frame; int f2C[3]; float vx; int p3C[7]; float vy; int p5C[7]; float vz; char p7C[0x124]; Mat44A mtx; };
struct Obj { char p0[0x50]; Ext *ext; char p54[0x34]; Entry *list; char p8C[0x44]; int layer; };
struct Cam { float scale; float f4[3]; float x, y; };
struct ImgC { char p[0x14]; int flags; };
struct ImgB { char p[8]; ImgC *c; };

extern "C" {
extern Cam *g_LayoutCamera;
extern Mat44A g_LayoutCameraMatrix;
int Layout_DrawPartB(Obj *, Entry *, int, int, float, float);
int Layout_DrawPartA(Obj *, Entry *, int, int, float, float);
int Layout_DrawPart(Obj *, Entry *, int, int, float, float);
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void Vfpu_Mat4Identity(Mat44A *);
void func_08998CAC(Mat44A *, Mat44A *, Vec4A *);
void func_08998BD4(Vec4A *, Mat44A *, Vec4A *);
TexRef *TexBank_GetImage(int);
int GfxCmd_PushCallback(void (*)(void), int, int);
int GfxCmd_PushRecolor(int, int, int);
int Gfx_DrawTiledImage(float, float, TexColorVertex *, int, int, int, int, int);
int Gfx_DrawPoly(float, float, TexColorVertex *, int, int, int, int, int);
void Gfx_SetRecolorMode3(void);
void Gfx_SetRecolorMode2(void);
void Gfx_ClearRecolorMode(void);
void Gfx_SetRecolorMode1(void);
}
inline Vec2WA ToCam(float x, float y) {
    Vec2WA r;
    r.x = x - g_LayoutCamera->x;
    r.y = y - g_LayoutCamera->y;
    return r;
}
#define TOVIEW(E, M) \
    if (E->flags & 0x20) { \
        Vec2WA d; \
        d = ToCam(M.m[3][0], M.m[3][1]); \
        M.m[3][0] = d.x; \
        M.m[3][1] = d.y; \
        if (g_LayoutCamera->scale != 1.0f) Vfpu_Mat4Mul(&M, &g_LayoutCameraMatrix, &M); \
        E->vx = M.m[3][0]; \
        E->vy = M.m[3][1]; \
        E->vz = M.m[3][2]; \
    }
inline void DrawQuad(TexColorVertex *v, TexRef *img, int id, Obj *o, Entry *e, int a, float x, float y) { if (((ImgB *)img->texture)->c->flags & 1) Gfx_DrawTiledImage(x, y, v, a, e->b, id, o->layer, e->pri); else Gfx_DrawPoly(x, y, v, a, e->b, id, o->layer, e->pri); }
#define DRAW_COLORED(COLOR, TEX_A) \
    for (i = 0; i < 4; i++) v[i].color = COLOR; \
    DrawQuad(v, img, id, o, e, TEX_A, x, y);
#define CORNER(i, X, Y) c[i].x = X; c[i].y = Y; c[i].z = 0.0f; c[i].w = 1.0f;
#define VPOS(i, X, Y) v[i].x = X; v[i].y = Y; v[i].z = 0.0f;
#define VUV(i, U, V) v[i].u = U; v[i].v = V;
int Layout_DrawPart(Obj *o, Entry *e, int color, int no, float x, float y)
{
    int alpha = color >> 24 & 0xFF;
    if (!alpha) return 1;
    if (e->flags & 8) return Layout_DrawPartA(o, e, color, no, x, y);
    if (e->flags & 0x10) return Layout_DrawPartB(o, e, color, no, x, y);
    int i;
    Mat44A m;
    Ext *ext = o->ext;
    int id = e->frame * 3 + 2;
    Mat44A t;
    Frame *fr = (Frame *)(e->anim + id);
    id = (e->flags & 0x400) ? e->tex : e->anim[id];
    memcpy(&m, &e->mtx, sizeof(Mat44A));
    TOVIEW(e, m)
    if (id != -1) {
        id = e->tex >> 16 << 16 | (id & 0xFFFF);
        TexRef *img = TexBank_GetImage(id);
        if (img) {
            float dx = 0.0f;
            float dy = dx;
            if (ext) {
                if (ext[no].flags & 0x400) dx = -((float)img->halfWidth * ext[no].sx * (1.0f / (ext[no].sx + 1.0f)));
                else if (ext[no].flags & 0x800) dx = (float)img->halfWidth * ext[no].sx * (1.0f / (ext[no].sx + 1.0f));
                if (ext[no].flags & 0x1000) dy = -((float)img->halfHeight * ext[no].sy * (1.0f / (ext[no].sy + 1.0f)));
                else if (ext[no].flags & 0x2000) dy = (float)img->halfHeight * ext[no].sy * (1.0f / (ext[no].sy + 1.0f));
            }
            Vec4A p;
            Vec4A c[4];
            TexColorVertex v[4];
            p.x = fr->x + dx;
            p.y = fr->y + dy;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4Identity(&t);
            func_08998CAC(&t, &t, &p);
            Vfpu_Mat4Mul(&m, &m, &t);
            VUV(0, 0.0f, 0.0f)
            VUV(1, (float)img->width, 0.0f)
            VUV(2, 0.0f, (float)img->height)
            VUV(3, (float)img->width, (float)img->height)
            if (e) {
                CORNER(0, -(float)img->halfWidth, -(float)img->halfHeight)
                CORNER(1, (float)img->halfWidth, -(float)img->halfHeight)
                CORNER(2, -(float)img->halfWidth, (float)img->halfHeight)
                CORNER(3, (float)img->halfWidth, (float)img->halfHeight)
                for (i = 0; i < 4; i++) {
                    func_08998BD4(&p, &m, &c[i]);
                    VPOS(i, p.x, p.y)
                }
            } else {
                VPOS(0, -(float)img->halfWidth, -(float)img->halfHeight)
                VPOS(1, (float)img->halfWidth, -(float)img->halfHeight)
                VPOS(2, -(float)img->halfWidth, (float)img->halfHeight)
                VPOS(3, (float)img->halfWidth, (float)img->halfHeight)
            }
            if (ext) {
                if (e->flags & 0x1000) {
                    GfxCmd_PushCallback(Gfx_SetRecolorMode3, o->layer, e->pri);
                    GfxCmd_PushRecolor(0xFF000000, o->layer, e->pri);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (ext[no].flags & 0x4000) {
                    GfxCmd_PushCallback(Gfx_SetRecolorMode2, o->layer, e->pri);
                    GfxCmd_PushRecolor(color, o->layer, e->pri);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (ext[no].flags & 0x8000) {
                    GfxCmd_PushCallback(Gfx_SetRecolorMode3, o->layer, e->pri);
                    GfxCmd_PushRecolor(color, o->layer, e->pri);
                    color = alpha << 24 | 0xFFFFFF;
                }
            }
            DRAW_COLORED(color, e->a)
            if (ext) {
                if ((ext[no].flags & 0xC000) || (e->flags & 0x1000)) GfxCmd_PushCallback(Gfx_ClearRecolorMode, o->layer, e->pri);
                if (ext[no].tint >> 24 & 0xFF) {
                    GfxCmd_PushCallback(Gfx_SetRecolorMode1, o->layer, e->pri);
                    GfxCmd_PushRecolor(ext[no].tint, o->layer, e->pri);
                    DRAW_COLORED(ext[no].tint, 0)
                    GfxCmd_PushCallback(Gfx_ClearRecolorMode, o->layer, e->pri);
                }
            }
        }
    }
    return 1;
}
