#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/tex_ref_funcs.h"
#include "game/render_queue_globals.h"
#ifdef __cplusplus
extern "C" {
#endif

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
#ifdef __cplusplus
}
#endif
