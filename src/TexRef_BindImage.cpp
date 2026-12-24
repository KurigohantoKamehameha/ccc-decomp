#include "game/tex_ref.h"
#include "game/texture.h"
#ifdef __cplusplus
extern "C" {
#endif

struct TexHolder { int imageCount, paletteCount; struct TexImage *info; };

extern int g_FrameIndex;
void func_08997110(int, int, int, int);
void func_0899728C(int, int, int, int, void *);
int sceGeEdramGetAddr(void);
void *PrimFilter_GetBuffer(void);
void TexRef_BindImage(struct TexRef *o) {
    if (o->flags & 4) {
        if (!(((struct TexHolder *)o->texture)->info->flags & 1)) {
            func_08997110(((struct TexHolder *)o->texture)->info->format, 0, 0, ((struct TexHolder *)o->texture)->info->swizzled);
            func_0899728C(0, ((struct TexHolder *)o->texture)->info->width, ((struct TexHolder *)o->texture)->info->height, ((struct TexHolder *)o->texture)->info->bufferWidth, ((struct TexHolder *)o->texture)->info->data);
        }
    } else if (o->flags & 2) {
        int vram = sceGeEdramGetAddr();
        int off = ((g_FrameIndex % 2) ^ 1) * 0x44000; int ptr = vram + off;
        func_08997110(1, 0, 0, 0);
        func_0899728C(0, 0x200, 0x200, 0x200, (void *)ptr);
    } else if (o->flags & 0x20) {
        func_08997110(1, 0, 0, 0);
        func_0899728C(0, 0x100, 0x80, 0x100, PrimFilter_GetBuffer());
    }
}
#ifdef __cplusplus
}
#endif
