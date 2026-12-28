#include "game/tex_ref.h"
#include "game/frame_globals.h"
#include "game/mem_funcs.h"
#include "game/palette.h"
#include "game/prim_filter_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"
#include "game/gu.h"
#include "game/vram.h"

TexRef *TexRef_Ctor(TexRef *texRef)
{
    texRef->texture = 0;
    return texRef;
}

void TexRef_Dtor(void *texRef, int flag)
{
    if (texRef && (flag & 1))
        Mem_Free(texRef);
}

void TexRef_QueueClut(TexRef *texRef)
{
    if (texRef->flags & 4) {
        unsigned short format = texRef->texture->image->format;
        if (format == 4 || format == 5 || format == 6 || format == 7) {
            unsigned short clutFormat = texRef->texture->palette->format;
            int *cmd = (int *)*g_RenderQueue;
            int blocks, colors;
            cmd[0] = 0xD;
            cmd[1] = clutFormat;
            cmd[2] = 0;
            cmd[3] = 0xFF;
            cmd[4] = 0;
            *g_RenderQueue += 0x14;
            *(int *)*g_RenderQueue = 0;
            blocks = TexRef_GetClutBlocks(texRef);
            cmd = (int *)*g_RenderQueue;
            colors = (int)texRef->texture->palette->colors;
            cmd[0] = 0xC;
            cmd[1] = blocks;
            cmd[2] = colors;
            *g_RenderQueue += 0xC;
            *(int *)*g_RenderQueue = 0;
        }
    }
}

typedef struct CmdBuf {
    unsigned int *cur;
} CmdBuf;

static inline void Cmd16(int a, int b, int c, int d)
{
    unsigned int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = 0x16;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    ((CmdBuf *)g_RenderQueue)->cur += 5;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

static inline void Cmd17(int a, int b, int c, int d, int e)
{
    unsigned int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = 0x17;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    p[5] = e;
    ((CmdBuf *)g_RenderQueue)->cur += 6;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

static inline void Cmd6(int a, int b)
{
    unsigned int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = 6;
    p[1] = a;
    p[2] = b;
    ((CmdBuf *)g_RenderQueue)->cur += 3;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

void TexRef_QueueImage(TexRef *texRef, int arg1)
{
    if ((texRef->flags & 4) && !(texRef->texture->image->flags & 1)) {
        Cmd16(texRef->texture->image->format, 0, 0, texRef->texture->image->swizzled);
        Cmd17(0, texRef->texture->image->width, texRef->texture->image->height, texRef->texture->image->bufferWidth,
            (int)texRef->texture->image->data);
        if ((unsigned)texRef->texture->image->format == 4 || (unsigned)texRef->texture->image->format == 5 ||
            (unsigned)texRef->texture->image->format == 6 || (unsigned)texRef->texture->image->format == 7)
            Cmd6(0, 1);
        else
            Cmd6(0, 1);
    }
}

Texture *TexRef_GetTexture(TexRef *texRef)
{
    return texRef->texture;
}

void TexRef_BindImage(TexRef *texRef, int arg1)
{
    if (texRef->flags & 4) {
        if (!(texRef->texture->image->flags & 1)) {
            sceGuTexMode(texRef->texture->image->format, 0, 0, texRef->texture->image->swizzled);
            sceGuTexImage(0, texRef->texture->image->width, texRef->texture->image->height,
                texRef->texture->image->bufferWidth, texRef->texture->image->data);
        }
    } else if (texRef->flags & 2) {
        int vram = (int)sceGeEdramGetAddr();
        int off = (((*(int *)&g_FrameIndex) % 2) ^ 1) * VRAM_FRAME1;
        int texturePtr = vram + off;
        sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, (void *)texturePtr);
    } else if (texRef->flags & 0x20) {
        sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
        sceGuTexImage(0, 0x100, 0x80, 0x100, PrimFilter_GetBuffer());
    }
}

unsigned int *TexRef_WriteImageCmds(TexRef *texRef, unsigned int *cursor, int unused)
{
    *cursor++ = texRef->texture->image->swizzled | 0xC2000000;
    *cursor++ = 0xC3000000 | (((texRef->texture->image->format >> 8) & 1) << 8) | texRef->texture->image->format;
    int hb = __builtin_allegrex_clz(texRef->texture->image->height);
    unsigned int dataAddr = (unsigned int)texRef->texture->image->data;
    int wb = __builtin_allegrex_clz(texRef->texture->image->width);
    int logWidth = 31 - wb;
    int logHeight = 31 - hb;
    int pitch = texRef->texture->image->bufferWidth;
    *cursor++ = (((dataAddr >> 24) & 0xF) << 16) | 0xA8000000 | pitch;
    *cursor++ = (dataAddr & 0xFFFFFF) | 0xA0000000;
    *cursor++ = (logHeight << 8) | 0xB8000000 | logWidth;
    *cursor++ = 0xC9010100;
    *cursor++ = 0xCB000000;
    return cursor;
}

unsigned int *TexRef_WriteClutCmds(TexRef *texRef, unsigned int *cursor)
{
    unsigned short format = texRef->texture->image->format;
    if (format == 4 || format == 5 || format == 6 || format == 7) {
        unsigned int blocks, colors;
        *cursor++ = texRef->texture->palette->format | 0xC500FF00;
        blocks = TexRef_GetClutBlocks(texRef);
        colors = (unsigned int)texRef->texture->palette->colors;
        *cursor++ = 0xB1000000 | ((colors >> 24) & 0xF) << 16;
        *cursor++ = 0xB0000000 | (colors & 0xFFFFFF);
        *cursor++ = 0xC4000000 | blocks;
    }
    return cursor;
}

int TexRef_GetClutCmdCount(TexRef *texRef)
{
    int format = texRef->texture->image->format;
    if (format == 4 || format == 5 || format == 6 || format == 7)
        return 4;
    return 0;
}

int TexRef_GetClutBlocks(TexRef *texRef)
{
    Palette *palette;
    int blocks;
    if (!(texRef->flags & 4))
        return 0;
    palette = texRef->texture->palette;
    blocks = palette->count / 16;
    if (palette->format == 3)
        blocks *= 2;
    if (blocks > 32)
        blocks = 32;
    return blocks;
}

int TexRef_GetClutSize(TexRef *texRef)
{
    unsigned short count;
    unsigned short format;
    Palette *palette;

    if (texRef->flags & 4) {
        palette = texRef->texture->palette;
        format = palette->format;
        count = palette->count;
        if ((int)format < 2) {
            if ((int)format >= 0) {
                return count * 2;
            }
            return 0;
        }
        if ((int)format >= 3) {
            if ((int)format < 4) {
                return count * 4;
            }
            return 0;
        }
        return count * 2;
    }
    return 0;
}

void TexRef_SetTexture(TexRef *texRef, void *textureArg)
{
    Texture *texture = (Texture *)textureArg;
    texRef->texture = texture;
    texRef->width = texture->image->width;
    texRef->height = texture->image->height;
    texRef->halfWidth = texRef->width >> 1;
    texRef->halfHeight = texRef->height >> 1;
    texRef->flags = 4;
}
