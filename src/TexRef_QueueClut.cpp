#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/tex_ref_funcs.h"
#include "game/render_queue_globals.h"

extern "C" {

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
}
