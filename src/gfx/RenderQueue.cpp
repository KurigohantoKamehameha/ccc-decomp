#include "game/gfx_funcs.h"
#include "game/gfx_globals.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"

extern "C" {
extern char D_08ABF17F[];
extern char D_08ADF17F[];
}

void RenderQueue_Init(void)
{
    g_RenderQueue = 0;
    D_08B672D4 = 0;
    g_MainDrawQueue = g_MainDrawBuffer;
    g_OverlayDrawQueue = g_OverlayDrawBuffer;
}

int *RenderQueue_RunTexMapMode(int *p)
{
    sceGuTexMapMode(p[1], p[2], p[3]);
    return p + 4;
}

int *RenderQueue_RunTexProjMapMode(int *p)
{
    sceGuTexProjMapMode(p[1]);
    return p + 2;
}

struct MtxCmd {
    int op;
    int pad[3];
    float m[16];
    int type;
    int pad2[3];
};

MtxCmd *RenderQueue_RunMatrix(MtxCmd *cmd)
{
    sceGuSetMatrix(cmd->type, cmd->m);
    return cmd + 1;
}

void RenderQueue_Select(int which)
{
    if (which == 0) {
        g_RenderQueue = &g_MainDrawQueue;
        D_08B672D4 = D_08ABF17F;
    } else if (which == 1) {
        g_RenderQueue = &g_OverlayDrawQueue;
        D_08B672D4 = D_08ADF17F;
    }
}

void RenderQueue_Flush(void)
{
    int *b = (int *)g_MainDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = (char *)b;
    b[0] = 0;
}

struct Fn {
    int op;
    unsigned char kind;
    int a, b, c;
};

void RenderQueue_Run(int *p)
{
    while (*p) {
        switch (*p) {
        case 21:
            sceGuMaterial(p[1], p[2]);
            p += 3;
            break;
        case 22:
            sceGuTexMode(p[1], p[2], p[3], p[4]);
            p += 5;
            break;
        case 23:
            sceGuTexImage(p[1], p[2], p[3], p[4], (const void *)p[5]);
            p += 6;
            break;
        case 24:
            p = RenderQueue_RunTexMapMode(p);
            break;
        case 25:
            p = RenderQueue_RunTexProjMapMode(p);
            break;
        case 26:
            p = (int *)RenderQueue_RunMatrix((MtxCmd *)p);
            break;
        case 29:
            sceGuDrawArray(p[1], (void *)p[2], p[3], (const void *)p[4], (const void *)p[5]);
            p += 6;
            break;
        case 20:
            Gfx_SetWorldMatrix(p + 4);
            p += 20;
            break;
        case 19:
            Gfx_PopMatrix();
            p += 1;
            break;
        case 18:
            Gfx_PushMatrix((Mat4 *)(p + 4));
            p += 20;
            break;
        case 17: {
            Fn *f = (Fn *)p;
            switch (f->kind) {
            case 0:
                sceGuColorFunc(f->a, f->b, f->c);
                break;
            case 1:
                sceGuAlphaFunc(f->a, f->b, f->c);
                break;
            case 2:
                sceGuStencilFunc(f->a, f->b, f->c);
                break;
            case 3:
                sceGuDepthFunc(f->a);
                break;
            }
            p += 5;
            break;
        }
        case 16:
            sceGuBlendFunc(p[1], p[2], p[3], p[4], p[5]);
            p += 6;
            break;
        case 15:
            sceGuDrawSprite(p[1], p[2], p[3], p[4], p[5], p[6], p[7]);
            p += 8;
            break;
        case 14:
            sceGuSpriteMode(p[1], p[2], p[3], p[4]);
            p += 5;
            break;
        case 13:
            sceGuClutMode(p[1], p[2], p[3], p[4]);
            p += 5;
            break;
        case 12:
            sceGuClutLoad(p[1], (void *)p[2]);
            p += 3;
            break;
        case 11:
            sceGuBoneMatrix(p[1], (const float *)(p + 4));
            p += 20;
            break;
        case 10:
            sceGuSetStatus(p[1], ((unsigned char *)p)[8]);
            p += 3;
            break;
        case 9:
            sceGuTexWrap(((unsigned char *)p)[4], ((unsigned char *)p)[5]);
            p += 2;
            break;
        case 8:
            sceGuFrontFace(((unsigned char *)p)[4]);
            p += 2;
            break;
        case 7:
            sceGuTexOffset(((float *)p)[1], ((float *)p)[2]);
            p += 3;
            break;
        case 6:
            sceGuTexFunc(p[1], p[2]);
            p += 3;
            break;
        case 5:
            sceGuModelColor(0, p[2], p[1], p[3]);
            p += 4;
            break;
        case 4:
            sceGuFog(((float *)p)[2], ((float *)p)[3], p[1]);
            p += 4;
            break;
        case 3:
            sceGuTexFilter(p[1], p[2]);
            p += 3;
            break;
        case 2:
            sceGuDepthMask(p[1]);
            p += 2;
            break;
        case 1:
            sceGuColorMaterial(p[1]);
            p += 2;
            break;
        case 27:
            ((void (*)(int))p[1])(p[2]);
            p += 3;
            break;
        case 28:
            sceGuAmbient((int *)p[1]);
            p += 2;
            break;
        case 30:
            sceGuCallMode(0);
            sceGuCallList((const void *)p[1]);
            p += 2;
            break;
        case 31:
            ((void (*)(int, void *, float))p[1])(p[2], p + 4, ((float *)p)[8]);
            p += 12;
            break;
        }
    }
}
