#include "game/addr.h"
#include "game/gfx_funcs.h"
#include "game/gfx_globals.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/force_inline.h"
#include "game/render_queue.h"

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
    if (which == RENDER_QUEUE_MAIN) {
        g_RenderQueue = &g_MainDrawQueue;
        D_08B672D4 = D_08ABF17F;
    } else if (which == RENDER_QUEUE_OVERLAY) {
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
        case QUEUE_MATERIAL:
            sceGuMaterial(cmd[1], cmd[2]);
            cmd += 3;
            break;
        case QUEUE_TEX_MODE:
            sceGuTexMode(cmd[1], cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case QUEUE_TEX_IMAGE:
            sceGuTexImage(cmd[1], cmd[2], cmd[3], cmd[4], (const void *)AS_POINTER(cmd[5]));
            cmd += 6;
            break;
        case QUEUE_TEX_MAP_MODE:
            cmd = RenderQueue_RunTexMapMode(cmd);
            break;
        case QUEUE_TEX_PROJ_MAP_MODE:
            cmd = RenderQueue_RunTexProjMapMode(cmd);
            break;
        case QUEUE_SET_MATRIX:
            cmd = (int *)RenderQueue_RunMatrix((MtxCmd *)cmd);
            break;
        case QUEUE_DRAW_ARRAY:
            sceGuDrawArray(cmd[1], (void *)AS_POINTER(cmd[2]), cmd[3], (const void *)AS_POINTER(cmd[4]),
                (const void *)AS_POINTER(cmd[5]));
            cmd += 6;
            break;
        case QUEUE_WORLD_MATRIX:
            Gfx_SetWorldMatrix(cmd + 4);
            cmd += 20;
            break;
        case QUEUE_POP_MATRIX:
            Gfx_PopMatrix();
            cmd += 1;
            break;
        case QUEUE_PUSH_MATRIX:
            Gfx_PushMatrix((Mat4 *)(cmd + 4));
            cmd += 20;
            break;
        case QUEUE_TEST_FUNC: {
            Fn *funcCmd = (Fn *)cmd;
            RunTestFunc(funcCmd);
            cmd += 5;
            break;
        }
        case QUEUE_BLEND_FUNC:
            sceGuBlendFunc(cmd[1], cmd[2], cmd[3], cmd[4], cmd[5]);
            cmd += 6;
            break;
        case QUEUE_DRAW_SPRITE:
            sceGuDrawSprite(cmd[1], cmd[2], cmd[3], cmd[4], cmd[5], cmd[6], cmd[7]);
            cmd += 8;
            break;
        case QUEUE_SPRITE_MODE:
            sceGuSpriteMode(cmd[1], cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case QUEUE_CLUT_MODE:
            sceGuClutMode(cmd[1], cmd[2], cmd[3], cmd[4]);
            cmd += 5;
            break;
        case QUEUE_CLUT_LOAD:
            sceGuClutLoad(cmd[1], (void *)AS_POINTER(cmd[2]));
            cmd += 3;
            break;
        case QUEUE_BONE_MATRIX:
            sceGuBoneMatrix(cmd[1], (const float *)(cmd + 4));
            cmd += 20;
            break;
        case QUEUE_STATUS:
            sceGuSetStatus(cmd[1], ((unsigned char *)cmd)[8]);
            cmd += 3;
            break;
        case QUEUE_TEX_WRAP:
            sceGuTexWrap(((unsigned char *)cmd)[4], ((unsigned char *)cmd)[5]);
            cmd += 2;
            break;
        case QUEUE_FRONT_FACE:
            sceGuFrontFace(((unsigned char *)cmd)[4]);
            cmd += 2;
            break;
        case QUEUE_TEX_OFFSET:
            sceGuTexOffset(((float *)cmd)[1], ((float *)cmd)[2]);
            cmd += 3;
            break;
        case QUEUE_TEX_FUNC:
            sceGuTexFunc(cmd[1], cmd[2]);
            cmd += 3;
            break;
        case QUEUE_MODEL_COLOR:
            sceGuModelColor(0, cmd[2], cmd[1], cmd[3]);
            cmd += 4;
            break;
        case QUEUE_FOG:
            sceGuFog(((float *)cmd)[2], ((float *)cmd)[3], cmd[1]);
            cmd += 4;
            break;
        case QUEUE_TEX_FILTER:
            sceGuTexFilter(cmd[1], cmd[2]);
            cmd += 3;
            break;
        case QUEUE_DEPTH_MASK:
            sceGuDepthMask(cmd[1]);
            cmd += 2;
            break;
        case QUEUE_COLOR_MATERIAL:
            sceGuColorMaterial(cmd[1]);
            cmd += 2;
            break;
        case QUEUE_CALLBACK:
            ((void (*)(Addr))AS_POINTER(cmd[1]))(cmd[2]);
            cmd += 3;
            break;
        case QUEUE_AMBIENT:
            sceGuAmbient((int *)AS_POINTER(cmd[1]));
            cmd += 2;
            break;
        case QUEUE_CALL_LIST:
            sceGuCallMode(0);
            sceGuCallList((const void *)AS_POINTER(cmd[1]));
            cmd += 2;
            break;
        case QUEUE_CALLBACK_WITH_MATRIX:
            ((void (*)(Addr, void *, float))AS_POINTER(cmd[1]))(cmd[2], cmd + 4, ((float *)cmd)[8]);
            cmd += 12;
            break;
        }
    }
}
