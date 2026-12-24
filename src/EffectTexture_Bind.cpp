#include "game/effect_texture.h"
#include "game/texture.h"

extern "C" {
struct Clut {
    unsigned short mode, count;
    char p[8];
    void *data;
};

void sceGuClutMode(int, int, int, int);
void sceGuClutLoad(int, void *);
void sceGuTexMode(int, int, int, int);
void sceGuTexImage(int, int, int, int, void *);

void EffectTexture_Bind(EffectTexture *effectTexture, signed char arg1)
{
    struct Texture *t = (Texture *)effectTexture->data;
    if (t && ((struct TexImage *)t->image)) {
        if (((struct TexImage *)t->image)->format >= 4) {
            int n;
            sceGuClutMode(((struct Clut *)t->palette)->mode, 0, 0xFF, 0);
            n = ((struct Clut *)t->palette)->count / 16;
            if (((struct Clut *)t->palette)->mode == 3)
                n *= 2;
            if (n > 0x20)
                n = 0x20;
            sceGuClutLoad(n, ((struct Clut *)t->palette)->data);
        }
        sceGuTexMode(((struct TexImage *)t->image)->format, 0, 0, ((struct TexImage *)t->image)->swizzled);
        sceGuTexImage(0, ((struct TexImage *)t->image)->width, ((struct TexImage *)t->image)->height,
            ((struct TexImage *)t->image)->bufferWidth, ((struct TexImage *)t->image)->data);
    }
}
}
