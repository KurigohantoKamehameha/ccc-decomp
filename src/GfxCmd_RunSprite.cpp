#include "game/tex_ref.h"
#include "game/gfx_cmds.h"

extern "C" {
typedef struct Vtx
{
    unsigned short u;
    unsigned short v;
    float x;
    float y;
    float z;
} Vtx;

extern void *sceGuGetMemory(int);
extern TexRef *Gfx_UseTexture(int);
extern void Gfx_BindTexture(TexRef *, int, int);
extern void Gfx_RotatePoint(float *, float *, float);
extern void sceGuColor(int);
extern void sceGuDrawArray(int, int, int, void *, void *);

int GfxCmd_RunSprite(GfxSpriteCmd *gfxSpriteCmd)
{
    Vtx *v = (Vtx *)sceGuGetMemory(0x40);
    TexRef *tex = Gfx_UseTexture(gfxSpriteCmd->texture);
    float w, h;
    if (!tex) {
        return 1;
    }
    Gfx_BindTexture(tex, gfxSpriteCmd->blend, gfxSpriteCmd->texture);
    w = (float)tex->halfWidth * gfxSpriteCmd->scaleX;
    h = (float)tex->halfHeight * gfxSpriteCmd->scaleY;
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
    if (gfxSpriteCmd->rotation != 0.0f) {
        Gfx_RotatePoint(&v[0].x, &v[0].y, gfxSpriteCmd->rotation);
        Gfx_RotatePoint(&v[1].x, &v[1].y, gfxSpriteCmd->rotation);
        Gfx_RotatePoint(&v[2].x, &v[2].y, gfxSpriteCmd->rotation);
        Gfx_RotatePoint(&v[3].x, &v[3].y, gfxSpriteCmd->rotation);
    }
    v[0].x += gfxSpriteCmd->centerX;
    v[0].y += gfxSpriteCmd->centerY;
    v[1].x += gfxSpriteCmd->centerX;
    v[1].y += gfxSpriteCmd->centerY;
    v[2].x += gfxSpriteCmd->centerX;
    v[2].y += gfxSpriteCmd->centerY;
    v[3].x += gfxSpriteCmd->centerX;
    v[3].y += gfxSpriteCmd->centerY;
    v[0].u = 0;
    v[0].v = 0;
    v[1].u = tex->width;
    v[1].v = 0;
    v[2].u = 0;
    v[2].v = tex->height;
    v[3].u = tex->width;
    v[3].v = tex->height;
    switch (gfxSpriteCmd->flip) {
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
    sceGuColor(gfxSpriteCmd->color);
    sceGuDrawArray(4, 0x800182, 4, 0, v);
    return 1;
}
}
