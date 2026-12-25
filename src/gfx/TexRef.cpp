#include "game/tex_ref.h"
#include "game/frame_globals.h"
#include "game/mem_funcs.h"
#include "game/palette.h"
#include "game/prim_filter_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_globals.h"
#include "game/tex_ref_funcs.h"
#include "game/texture.h"

extern "C" {
int sceGeEdramGetAddr(void);
}

TexRef *TexRef_Ctor(TexRef *texRef)
{
    texRef->texture = 0;
    return texRef;
}

void TexRef_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void TexRef_QueueClut(TexRef *texRef)
{
    if (texRef->flags & 4) {
        unsigned short f = ((struct TexImage *)((struct Texture *)texRef->texture)->image)->format;
        if (f == 4 || f == 5 || f == 6 || f == 7) {
            unsigned short id = ((struct Palette *)((struct Texture *)texRef->texture)->palette)->format;
            int *c = (int *)*g_RenderQueue;
            int k, v;
            c[0] = 0xD;
            c[1] = id;
            c[2] = 0;
            c[3] = 0xFF;
            c[4] = 0;
            *g_RenderQueue += 0x14;
            *(int *)*g_RenderQueue = 0;
            k = TexRef_GetClutBlocks(texRef);
            c = (int *)*g_RenderQueue;
            v = (int)(((struct Palette *)((struct Texture *)texRef->texture)->palette)->colors);
            c[0] = 0xC;
            c[1] = k;
            c[2] = v;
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
    if ((texRef->flags & 4) && !(((Texture *)texRef->texture)->image->flags & 1)) {
        Cmd16(((Texture *)texRef->texture)->image->format, 0, 0, ((Texture *)texRef->texture)->image->swizzled);
        Cmd17(0, ((Texture *)texRef->texture)->image->width, ((Texture *)texRef->texture)->image->height,
            ((Texture *)texRef->texture)->image->bufferWidth, (int)(((Texture *)texRef->texture)->image->data));
        if ((unsigned)((Texture *)texRef->texture)->image->format == 4 ||
            (unsigned)((Texture *)texRef->texture)->image->format == 5 ||
            (unsigned)((Texture *)texRef->texture)->image->format == 6 ||
            (unsigned)((Texture *)texRef->texture)->image->format == 7)
            Cmd6(0, 1);
        else
            Cmd6(0, 1);
    }
}

Texture *TexRef_GetTexture(TexRef *texRef)
{
    return ((Texture *)texRef->texture);
}

void TexRef_BindImage(TexRef *texRef, int arg1)
{
    if (texRef->flags & 4) {
        if (!(((struct Texture *)texRef->texture)->image->flags & 1)) {
            sceGuTexMode(((struct Texture *)texRef->texture)->image->format, 0, 0,
                ((struct Texture *)texRef->texture)->image->swizzled);
            sceGuTexImage(0, ((struct Texture *)texRef->texture)->image->width,
                ((struct Texture *)texRef->texture)->image->height,
                ((struct Texture *)texRef->texture)->image->bufferWidth,
                ((struct Texture *)texRef->texture)->image->data);
        }
    } else if (texRef->flags & 2) {
        int vram = sceGeEdramGetAddr();
        int off = (((*(int *)&g_FrameIndex) % 2) ^ 1) * 0x44000;
        int ptr = vram + off;
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, (void *)ptr);
    } else if (texRef->flags & 0x20) {
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, 0x100, 0x80, 0x100, PrimFilter_GetBuffer());
    }
}

inline int Log2(int v)
{
    return 31 - __builtin_allegrex_clz(v);
}

unsigned int *TexRef_WriteImageCmds(TexRef *texRef, unsigned int *p)
{
    *p++ = ((TexImage *)((Texture *)texRef->texture)->image)->swizzled | 0xC2000000;
    *p++ = 0xC3000000 | (((((TexImage *)((Texture *)texRef->texture)->image)->format >> 8) & 1) << 8) |
           ((TexImage *)((Texture *)texRef->texture)->image)->format;
    int hb = __builtin_allegrex_clz(((TexImage *)((Texture *)texRef->texture)->image)->height);
    unsigned int c = (unsigned int)((TexImage *)((Texture *)texRef->texture)->image)->data;
    int wb = __builtin_allegrex_clz(((TexImage *)((Texture *)texRef->texture)->image)->width);
    int tw = 31 - wb;
    int th = 31 - hb;
    int pitch = ((TexImage *)((Texture *)texRef->texture)->image)->bufferWidth;
    *p++ = (((c >> 24) & 0xF) << 16) | 0xA8000000 | pitch;
    *p++ = (c & 0xFFFFFF) | 0xA0000000;
    *p++ = (th << 8) | 0xB8000000 | tw;
    *p++ = 0xC9010100;
    *p++ = 0xCB000000;
    return p;
}

unsigned int *TexRef_WriteClutCmds(TexRef *texRef, unsigned int *c)
{
    unsigned short f = ((TexImage *)((Texture *)texRef->texture)->image)->format;
    if (f == 4 || f == 5 || f == 6 || f == 7) {
        unsigned int k, v;
        *c++ = ((Palette *)((Texture *)texRef->texture)->palette)->format | 0xC500FF00;
        k = TexRef_GetClutBlocks(texRef);
        v = (unsigned int)(((Palette *)((Texture *)texRef->texture)->palette)->colors);
        *c++ = 0xB1000000 | ((v >> 24) & 0xF) << 16;
        *c++ = 0xB0000000 | (v & 0xFFFFFF);
        *c++ = 0xC4000000 | k;
    }
    return c;
}

struct TexHdr {
    unsigned short type;
    unsigned short x;
    unsigned short w;
    unsigned short h;
};

struct Tex {
    int a, b;
    TexHdr *hdr;
};

int TexRef_GetClutCmdCount(TexRef *texRef)
{
    int t = ((Tex *)texRef->texture)->hdr->type;
    if (t == 4 || t == 5 || t == 6 || t == 7)
        return 4;
    return 0;
}

struct R {
    int pad[3];
    Palette *palette;
};

int TexRef_GetClutBlocks(TexRef *texRef)
{
    Palette *palette;
    int n;
    if (!(texRef->flags & 4))
        return 0;
    palette = ((R *)texRef->texture)->palette;
    n = palette->count / 16;
    if (palette->format == 3)
        n *= 2;
    if (n > 32)
        n = 32;
    return n;
}

int TexRef_GetClutSize(TexRef *texRef)
{
    unsigned short temp_a0;
    unsigned short temp_a1;
    void *temp_a0_2;

    if ((*(int *)((char *)texRef + 0)) & 4) {
        temp_a0_2 = (*(void **)((char *)((*(void **)((char *)texRef + 0x14))) + 0xC));
        temp_a1 = (*(unsigned short *)((char *)temp_a0_2 + 0));
        temp_a0 = (*(unsigned short *)((char *)temp_a0_2 + 2));
        if ((int)temp_a1 < 2) {
            if ((int)temp_a1 >= 0) {
                return temp_a0 * 2;
            }

            return 0;
        }
        if ((int)temp_a1 >= 3) {
            if ((int)temp_a1 < 4) {
                return temp_a0 * 4;
            }

            return 0;
        }
        return temp_a0 * 2;
    }
    return 0;
}

void TexRef_SetTexture(TexRef *texRef, void *tArg)
{
    Tex *texture = (Tex *)tArg;
    texRef->texture = texture;
    texRef->width = texture->hdr->w;
    texRef->height = texture->hdr->h;
    texRef->halfWidth = texRef->width >> 1;
    texRef->halfHeight = texRef->height >> 1;
    texRef->flags = 4;
}
