#include "game/tex_ref.h"
#include "game/texture.h"
#ifdef __cplusplus
extern "C" {
#endif

extern int g_FrameIndex;
void sceGuTexMode(int, int, int, int);
void sceGuTexImage(int, int, int, int, void *);
int sceGeEdramGetAddr(void);
void *PrimFilter_GetBuffer(void);

void TexRef_BindImage(TexRef *texRef, int arg1)
{
    if (texRef->flags & 4) {
        if (!(((struct Texture *)texRef->texture)->image->flags & 1)) {
            sceGuTexMode(
                ((struct Texture *)texRef->texture)->image->format, 0, 0, ((struct Texture *)texRef->texture)->image->swizzled);
            sceGuTexImage(0, ((struct Texture *)texRef->texture)->image->width,
                ((struct Texture *)texRef->texture)->image->height, ((struct Texture *)texRef->texture)->image->bufferWidth,
                ((struct Texture *)texRef->texture)->image->data);
        }
    } else if (texRef->flags & 2) {
        int vram = sceGeEdramGetAddr();
        int off = ((g_FrameIndex % 2) ^ 1) * 0x44000;
        int ptr = vram + off;
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, (void *)ptr);
    } else if (texRef->flags & 0x20) {
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, 0x100, 0x80, 0x100, PrimFilter_GetBuffer());
    }
}
#ifdef __cplusplus
}
#endif
