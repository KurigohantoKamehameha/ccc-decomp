#include "game/tex_ref.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct TexInfo { unsigned short f0, f2, f4, f6, f8, fA; int fC; int f10; int flags; } TexInfo;
typedef struct Tex { int f0, f4; TexInfo *info; } Tex;

typedef struct CmdBuf { unsigned int *cur; } CmdBuf;
extern CmdBuf *g_RenderQueue;
static inline void Cmd16(int a, int b, int c, int d) { unsigned int *p = g_RenderQueue->cur; p[0] = 0x16; p[1] = a; p[2] = b; p[3] = c; p[4] = d; g_RenderQueue->cur += 5; *g_RenderQueue->cur = 0; }
static inline void Cmd17(int a, int b, int c, int d, int e) { unsigned int *p = g_RenderQueue->cur; p[0] = 0x17; p[1] = a; p[2] = b; p[3] = c; p[4] = d; p[5] = e; g_RenderQueue->cur += 6; *g_RenderQueue->cur = 0; }
static inline void Cmd6(int a, int b) { unsigned int *p = g_RenderQueue->cur; p[0] = 6; p[1] = a; p[2] = b; g_RenderQueue->cur += 3; *g_RenderQueue->cur = 0; }
void TexRef_QueueImage(TexRef *o) {
    if ((o->flags & 4) && !(((Tex *)o->texture)->info->flags & 1)) {
        Cmd16(((Tex *)o->texture)->info->f0, 0, 0, ((Tex *)o->texture)->info->f2);
        Cmd17(0, ((Tex *)o->texture)->info->f4, ((Tex *)o->texture)->info->f6, ((Tex *)o->texture)->info->f8, ((Tex *)o->texture)->info->f10);
        if ((unsigned)((Tex *)o->texture)->info->f0 == 4 || (unsigned)((Tex *)o->texture)->info->f0 == 5 || (unsigned)((Tex *)o->texture)->info->f0 == 6 || (unsigned)((Tex *)o->texture)->info->f0 == 7) Cmd6(0, 1);
        else Cmd6(0, 1);
    }
}
#ifdef __cplusplus
}
#endif
