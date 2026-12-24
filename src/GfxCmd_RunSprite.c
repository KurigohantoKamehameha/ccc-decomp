#include "game/tex_ref.h"

typedef struct {
    unsigned short u;
    unsigned short v;
    float x;
    float y;
    float z;
} Vtx;

typedef struct {
    int type;
    int next;
    float centerX;
    float centerY;
    float scaleX;
    float scaleY;
    float rotation;
    int flip;
    int texture;
    int blend;
    int color;
} Sprite;
extern void *sceGuGetMemory(int);
extern TexRef *Gfx_UseTexture(int);
extern void Gfx_BindTexture(TexRef *, int, int);
extern void Gfx_RotatePoint(float *, float *, float);
extern void func_08996FA8(int);
extern void sceGuDrawArray(int, int, int, void *, void *);
int GfxCmd_RunSprite(Sprite *s) {
    Vtx *v = (Vtx *)sceGuGetMemory(0x40);
    TexRef *tex = Gfx_UseTexture(s->texture);
    float w, h;
    if (!tex) {
        return 1;
    }
    Gfx_BindTexture(tex, s->blend, s->texture);
    w = (float)tex->halfWidth * s->scaleX;
    h = (float)tex->halfHeight * s->scaleY;
    v[0].x = -w;
    v[0].y = -h;
    v[0].z = 0.0f;
    v[1].x = w;
    v[1].y = -h;
    v[1].z = 0.0f;
    v[2].x = -w;
    v[2].y = h;
    v[2].z = 0.0f;
    v[3].x = w;
    v[3].y = h;
    v[3].z = 0.0f;
    if (s->rotation != 0.0f) {
        Gfx_RotatePoint(&v[0].x, &v[0].y, s->rotation);
        Gfx_RotatePoint(&v[1].x, &v[1].y, s->rotation);
        Gfx_RotatePoint(&v[2].x, &v[2].y, s->rotation);
        Gfx_RotatePoint(&v[3].x, &v[3].y, s->rotation);
    }
    v[0].x += s->centerX;
    v[0].y += s->centerY;
    v[1].x += s->centerX;
    v[1].y += s->centerY;
    v[2].x += s->centerX;
    v[2].y += s->centerY;
    v[3].x += s->centerX;
    v[3].y += s->centerY;
    v[0].u = 0;
    v[0].v = 0;
    v[1].u = tex->width;
    v[1].v = 0;
    v[2].u = 0;
    v[2].v = tex->height;
    v[3].u = tex->width;
    v[3].v = tex->height;
    switch (s->flip) {
    case 1: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u2;
        float v2;
        v[0].u = v[1].u;
        v[0].v = v[1].v;
        v[1].u = u0;
        v[1].v = v0;
        u2 = v[2].u;
        v2 = v[2].v;
        v[2].u = v[3].u;
        v[2].v = v[3].v;
        v[3].u = u2;
        v[3].v = v2;
        break;
    }
    case 2: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u1;
        float v1;
        v[0].u = v[2].u;
        v[0].v = v[2].v;
        v[2].u = u0;
        v[2].v = v0;
        u1 = v[1].u;
        v1 = v[1].v;
        v[1].u = v[3].u;
        v[1].v = v[3].v;
        v[3].u = u1;
        v[3].v = v1;
        break;
    }
    case 3: {
        float u0 = v[0].u;
        float v0 = v[0].v;
        float u1;
        float v1;
        v[0].u = v[3].u;
        v[0].v = v[3].v;
        v[3].u = u0;
        v[3].v = v0;
        u1 = v[1].u;
        v1 = v[1].v;
        v[1].u = v[2].u;
        v[1].v = v[2].v;
        v[2].u = u1;
        v[2].v = v1;
        break;
    }
    }
    func_08996FA8(s->color);
    sceGuDrawArray(4, 0x800182, 4, 0, v);
    return 1;
}
