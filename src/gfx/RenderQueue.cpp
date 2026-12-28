#include "game/gfx_funcs.h"
#include "game/gfx_globals.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/force_inline.h"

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

int *RenderQueue_RunTexMapMode(int *cmd)
{
    sceGuTexMapMode(cmd[1], cmd[2], cmd[3]);
    return cmd + 4;
}

int *RenderQueue_RunTexProjMapMode(int *cmd)
{
    sceGuTexProjMapMode(cmd[1]);
    return cmd + 2;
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
    int *buffer = (int *)g_MainDrawBuffer;
    RenderQueue_Run(buffer);
    g_MainDrawQueue = (char *)buffer;
    buffer[0] = 0;
}

struct Fn {
    int op;
    unsigned char kind;
    int a, b, c;
};

FORCE_INLINE void RunTestFunc(Fn *funcCmd)
{
    switch (funcCmd->kind) {
    case 0:
        sceGuColorFunc(funcCmd->a, funcCmd->b, funcCmd->c);
        break;
    case 1:
        sceGuAlphaFunc(funcCmd->a, funcCmd->b, funcCmd->c);
        break;
    case 2:
        sceGuStencilFunc(funcCmd->a, funcCmd->b, funcCmd->c);
        break;
    case 3:
        sceGuDepthFunc(funcCmd->a);
        break;
    }
}

void RenderQueue_Run(int *cmd)
{
    while (*cmd) {
        switch (*cmd) {
        case 21:
            sceGuMaterial(cmd[1], cmd[2]);
            cmd += 3;
            break;
        case 22:
            sceGuTexMode(cmd[1], cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case 23:
            sceGuTexImage(cmd[1], cmd[2], cmd[3], cmd[4], (const void *)cmd[5]);
            cmd += 6;
            break;
        case 24:
            cmd = RenderQueue_RunTexMapMode(cmd);
            break;
        case 25:
            cmd = RenderQueue_RunTexProjMapMode(cmd);
            break;
        case 26:
            cmd = (int *)RenderQueue_RunMatrix((MtxCmd *)cmd);
            break;
        case 29:
            sceGuDrawArray(cmd[1], (void *)cmd[2], cmd[3], (const void *)cmd[4], (const void *)cmd[5]);
            cmd += 6;
            break;
        case 20:
            Gfx_SetWorldMatrix(cmd + 4);
            cmd += 20;
            break;
        case 19:
            Gfx_PopMatrix();
            cmd += 1;
            break;
        case 18:
            Gfx_PushMatrix((Mat4 *)(cmd + 4));
            cmd += 20;
            break;
        case 17: {
            Fn *funcCmd = (Fn *)cmd;
            RunTestFunc(funcCmd);
            cmd += 5;
            break;
        }
        case 16:
            sceGuBlendFunc(cmd[1], cmd[2], cmd[3], cmd[4], cmd[5]);
            cmd += 6;
            break;
        case 15:
            sceGuDrawSprite(cmd[1], cmd[2], cmd[3], cmd[4], cmd[5], cmd[6], cmd[7]);
            cmd += 8;
            break;
        case 14:
            sceGuSpriteMode(cmd[1], cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case 13:
            sceGuClutMode(cmd[1], cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case 12:
            sceGuClutLoad(cmd[1], (void *)cmd[2]);
            cmd += 3;
            break;
        case 11:
            sceGuBoneMatrix(cmd[1], (const float *)(cmd + 4));
            cmd += 20;
            break;
        case 10:
            sceGuSetStatus(cmd[1], ((unsigned char *)cmd)[8]);
            cmd += 3;
            break;
        case 9:
            sceGuTexWrap(((unsigned char *)cmd)[4], ((unsigned char *)cmd)[5]);
            cmd += 2;
            break;
        case 8:
            sceGuFrontFace(((unsigned char *)cmd)[4]);
            cmd += 2;
            break;
        case 7:
            sceGuTexOffset(((float *)cmd)[1], ((float *)cmd)[2]);
            cmd += 3;
            break;
        case 6:
            sceGuTexFunc(cmd[1], cmd[2]);
            cmd += 3;
            break;
        case 5:
            sceGuModelColor(0, cmd[2], cmd[1], cmd[3]);
            cmd += 4;
            break;
        case 4:
            sceGuFog(((float *)cmd)[2], ((float *)cmd)[3], cmd[1]);
            cmd += 4;
            break;
        case 3:
            sceGuTexFilter(cmd[1], cmd[2]);
            cmd += 3;
            break;
        case 2:
            sceGuDepthMask(cmd[1]);
            cmd += 2;
            break;
        case 1:
            sceGuColorMaterial(cmd[1]);
            cmd += 2;
            break;
        case 27:
            ((void (*)(int))cmd[1])(cmd[2]);
            cmd += 3;
            break;
        case 28:
            sceGuAmbient((int *)cmd[1]);
            cmd += 2;
            break;
        case 30:
            sceGuCallMode(0);
            sceGuCallList((const void *)cmd[1]);
            cmd += 2;
            break;
        case 31:
            ((void (*)(int, void *, float))cmd[1])(cmd[2], cmd + 4, ((float *)cmd)[8]);
            cmd += 12;
            break;
        }
    }
}
