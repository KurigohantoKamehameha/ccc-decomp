#include "game/tex_ref.h"
#include "game/texture.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct CmdBuf {
    unsigned int *cur;
} CmdBuf;

extern CmdBuf *g_RenderQueue;

static inline void Cmd16(int a, int b, int c, int d)
{
    unsigned int *p = g_RenderQueue->cur;
    p[0] = 0x16;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    g_RenderQueue->cur += 5;
    *g_RenderQueue->cur = 0;
}

static inline void Cmd17(int a, int b, int c, int d, int e)
{
    unsigned int *p = g_RenderQueue->cur;
    p[0] = 0x17;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    p[5] = e;
    g_RenderQueue->cur += 6;
    *g_RenderQueue->cur = 0;
}

static inline void Cmd6(int a, int b)
{
    unsigned int *p = g_RenderQueue->cur;
    p[0] = 6;
    p[1] = a;
    p[2] = b;
    g_RenderQueue->cur += 3;
    *g_RenderQueue->cur = 0;
}

void TexRef_QueueImage(TexRef *o)
{
    if ((o->flags & 4) && !(((Texture *)o->texture)->image->flags & 1)) {
        Cmd16(((Texture *)o->texture)->image->format, 0, 0, ((Texture *)o->texture)->image->swizzled);
        Cmd17(0, ((Texture *)o->texture)->image->width, ((Texture *)o->texture)->image->height,
            ((Texture *)o->texture)->image->bufferWidth, (int)(((Texture *)o->texture)->image->data));
        if ((unsigned)((Texture *)o->texture)->image->format == 4 ||
            (unsigned)((Texture *)o->texture)->image->format == 5 ||
            (unsigned)((Texture *)o->texture)->image->format == 6 ||
            (unsigned)((Texture *)o->texture)->image->format == 7)
            Cmd6(0, 1);
        else
            Cmd6(0, 1);
    }
}
#ifdef __cplusplus
}
#endif
