#include "game/ref.h"
#include "game/addr.h"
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
#include "game/render_queue.h"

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
    if (texRef->flags & TEX_REF_TEXTURE) {
        unsigned short format = texRef->texture->image->format;
        if (format == GU_FORMAT_CLUT4 || format == GU_FORMAT_CLUT8 || format == GU_FORMAT_CLUT16 ||
            format == GU_FORMAT_CLUT32) {
            unsigned short clutFormat = texRef->texture->palette->format;
            int *cmd = (int *)*g_RenderQueue;
            int blocks, colors;
            cmd[0] = QUEUE_CLUT_MODE;
            cmd[1] = clutFormat;
            cmd[2] = 0;
            cmd[3] = 0xFF;
            cmd[4] = 0;
            *g_RenderQueue += 0x14;
            *(int *)*g_RenderQueue = 0;
            blocks = TexRef_GetClutBlocks(texRef);
            cmd = (int *)*g_RenderQueue;
            colors = (Addr)texRef->texture->palette->colors;
            cmd[0] = QUEUE_CLUT_LOAD;
            cmd[1] = blocks;
            cmd[2] = colors;
            *g_RenderQueue += 0xC;
            *(int *)*g_RenderQueue = 0;
        }
    }
}

typedef struct CmdBuf {
    REF(unsigned int) cur;
} CmdBuf;

static inline void QueueTexMode(int a, int b, int c, int d)
{
    unsigned int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = QUEUE_TEX_MODE;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    ((CmdBuf *)g_RenderQueue)->cur += 5;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

static inline void QueueTexImage(int a, int b, int c, int d, Addr e)
{
    unsigned int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = QUEUE_TEX_IMAGE;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    p[5] = e;
    ((CmdBuf *)g_RenderQueue)->cur += 6;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

static inline void QueueTexFunc(int a, int b)
{
    unsigned int *p = ((CmdBuf *)g_RenderQueue)->cur;
    p[0] = QUEUE_TEX_FUNC;
    p[1] = a;
    p[2] = b;
    ((CmdBuf *)g_RenderQueue)->cur += 3;
    *((CmdBuf *)g_RenderQueue)->cur = 0;
}

void TexRef_QueueImage(TexRef *texRef, int arg1)
{
    if ((texRef->flags & TEX_REF_TEXTURE) && !(texRef->texture->image->flags & TEX_IMAGE_TILED)) {
        QueueTexMode(texRef->texture->image->format, 0, 0, texRef->texture->image->swizzled);
        QueueTexImage(0, texRef->texture->image->width, texRef->texture->image->height,
            texRef->texture->image->bufferWidth, (Addr)texRef->texture->image->data);
        if ((unsigned)texRef->texture->image->format == GU_FORMAT_CLUT4 ||
            (unsigned)texRef->texture->image->format == GU_FORMAT_CLUT8 ||
            (unsigned)texRef->texture->image->format == GU_FORMAT_CLUT16 ||
            (unsigned)texRef->texture->image->format == GU_FORMAT_CLUT32)
            QueueTexFunc(0, 1);
        else
            QueueTexFunc(0, 1);
    }
}

Texture *TexRef_GetTexture(TexRef *texRef)
{
    return texRef->texture;
}

void TexRef_BindImage(TexRef *texRef, int arg1)
{
    if (texRef->flags & TEX_REF_TEXTURE) {
        if (!(texRef->texture->image->flags & TEX_IMAGE_TILED)) {
            sceGuTexMode(texRef->texture->image->format, 0, 0, texRef->texture->image->swizzled);
            sceGuTexImage(0, texRef->texture->image->width, texRef->texture->image->height,
                texRef->texture->image->bufferWidth, texRef->texture->image->data);
        }
    } else if (texRef->flags & TEX_REF_SCREEN) {
        Addr vram = (Addr)sceGeEdramGetAddr();
        int off = (((*(int *)&g_FrameIndex) % 2) ^ 1) * VRAM_FRAME1;
        Addr texturePtr = vram + off;
        sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, (void *)texturePtr);
    } else if (texRef->flags & TEX_REF_PRIM_FILTER) {
        sceGuTexMode(GU_FORMAT_5551, 0, 0, 0);
        sceGuTexImage(0, 0x100, 0x80, 0x100, PrimFilter_GetBuffer());
    }
}

unsigned int *TexRef_WriteImageCmds(TexRef *texRef, unsigned int *cursor, int unused)
{
    *cursor++ = texRef->texture->image->swizzled | 0xC2000000;
    *cursor++ = 0xC3000000 | (((texRef->texture->image->format >> 8) & 1) << 8) | texRef->texture->image->format;
    int hb = __builtin_allegrex_clz(texRef->texture->image->height);
    UAddr dataAddr = (UAddr)texRef->texture->image->data;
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
    if (format == GU_FORMAT_CLUT4 || format == GU_FORMAT_CLUT8 || format == GU_FORMAT_CLUT16 ||
        format == GU_FORMAT_CLUT32) {
        unsigned int blocks, colors;
        *cursor++ = texRef->texture->palette->format | 0xC500FF00;
        blocks = TexRef_GetClutBlocks(texRef);
        colors = (UAddr)texRef->texture->palette->colors;
        *cursor++ = 0xB1000000 | ((colors >> 24) & 0xF) << 16;
        *cursor++ = 0xB0000000 | (colors & 0xFFFFFF);
        *cursor++ = 0xC4000000 | blocks;
    }
    return cursor;
}

int TexRef_GetClutCmdCount(TexRef *texRef)
{
    int format = texRef->texture->image->format;
    if (format == GU_FORMAT_CLUT4 || format == GU_FORMAT_CLUT8 || format == GU_FORMAT_CLUT16 ||
        format == GU_FORMAT_CLUT32)
        return 4;
    return 0;
}

int TexRef_GetClutBlocks(TexRef *texRef)
{
    Palette *palette;
    int blocks;
    if (!(texRef->flags & TEX_REF_TEXTURE))
        return 0;
    palette = texRef->texture->palette;
    blocks = palette->count / 16;
    if (palette->format == GU_FORMAT_8888)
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

    if (texRef->flags & TEX_REF_TEXTURE) {
        palette = texRef->texture->palette;
        format = palette->format;
        count = palette->count;
        if ((int)format < GU_FORMAT_4444) {
            if ((int)format >= GU_FORMAT_565) {
                return count * 2;
            }
            return 0;
        }
        if ((int)format >= GU_FORMAT_8888) {
            if ((int)format <= GU_FORMAT_8888) {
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
    texRef->flags = TEX_REF_TEXTURE;
}
