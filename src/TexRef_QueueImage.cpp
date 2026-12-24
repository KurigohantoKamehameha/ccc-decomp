#include "game/tex_ref.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct TexInfo { unsigned short format, swizzled, width, height, bufferWidth, fA; int size; int data; int flags; } TexInfo;
typedef struct Tex { int imageCount, paletteCount; TexInfo *info; } Tex;

typedef struct CmdBuf { unsigned int *cur; } CmdBuf;
extern CmdBuf *g_RenderQueue;
static inline void Cmd16(int a, int b, int c, int d) { unsigned int *p = g_RenderQueue->cur; p[0] = 0x16; p[1] = a; p[2] = b; p[3] = c; p[4] = d; g_RenderQueue->cur += 5; *g_RenderQueue->cur = 0; }
static inline void Cmd17(int a, int b, int c, int d, int e) { unsigned int *p = g_RenderQueue->cur; p[0] = 0x17; p[1] = a; p[2] = b; p[3] = c; p[4] = d; p[5] = e; g_RenderQueue->cur += 6; *g_RenderQueue->cur = 0; }
static inline void Cmd6(int a, int b) { unsigned int *p = g_RenderQueue->cur; p[0] = 6; p[1] = a; p[2] = b; g_RenderQueue->cur += 3; *g_RenderQueue->cur = 0; }
void TexRef_QueueImage(TexRef *o) {
    if ((o->flags & 4) && !(((Tex *)o->texture)->info->flags & 1)) {
        Cmd16(((Tex *)o->texture)->info->format, 0, 0, ((Tex *)o->texture)->info->swizzled);
        Cmd17(0, ((Tex *)o->texture)->info->width, ((Tex *)o->texture)->info->height, ((Tex *)o->texture)->info->bufferWidth, ((Tex *)o->texture)->info->data);
        if ((unsigned)((Tex *)o->texture)->info->format == 4 || (unsigned)((Tex *)o->texture)->info->format == 5 || (unsigned)((Tex *)o->texture)->info->format == 6 || (unsigned)((Tex *)o->texture)->info->format == 7) Cmd6(0, 1);
        else Cmd6(0, 1);
    }
}
#ifdef __cplusplus
}
#endif
