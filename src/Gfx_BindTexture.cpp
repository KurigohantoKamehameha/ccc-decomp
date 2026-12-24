#include "game/tex_ref.h"
#include "game/palette.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct Tex {
    int pad0[3];
    Palette *clut;
} Tex;

extern int g_CurrentBlend;
extern int g_RecolorMode;
extern int D_08A29810[1];
int TexRef_GetClutSize(TexRef *);
void *func_089966EC(int, int);
void Gfx_RecolorClut(Tex *, int, void *, void *);
void sceGuClutMode(int, int, int, int);
int TexRef_GetClutBlocks(TexRef *);
void sceGuClutLoad(int, const void *);
void sceGuBlendFunc(int, int, int, int, int);

void Gfx_BindTexture(TexRef *o, int mode)
{
    int *cur = &g_CurrentBlend;
    int newBlend = mode & 0xFF00;
    if (o) {
        if (o->flags & 4) {
            if (g_RecolorMode != -1) {
                void *p = func_089966EC(0x10, TexRef_GetClutSize(o));
                if (p) {
                    if (o->flags & 4)
                        Gfx_RecolorClut(((Tex *)o->texture), 0xFF, p, ((Tex *)o->texture)->clut->colors);
                    sceGuClutMode(((Tex *)o->texture)->clut->format, 0, 0xFF, 0);
                    sceGuClutLoad(TexRef_GetClutBlocks(o), p);
                }
            } else {
                sceGuClutMode(((Tex *)o->texture)->clut->format, 0, 0xFF, mode & 0xFF);
                sceGuClutLoad(TexRef_GetClutBlocks(o), ((Tex *)o->texture)->clut->colors);
            }
        } else if (!(o->flags & 2)) {
            if (o->flags & 1) {
                sceGuClutMode(2, 0, 0xFF, 0);
                sceGuClutLoad(1, D_08A29810);
            }
        }
    }
    if (newBlend != g_CurrentBlend) {
        g_CurrentBlend = newBlend;
        switch (newBlend) {
        case 0x100:
            sceGuBlendFunc(0, 2, 10, 0, -1);
            break;
        case 0x200:
            sceGuBlendFunc(2, 2, 10, 0, -1);
            break;
        case 0x300:
            sceGuBlendFunc(1, 2, 0, 0, 0);
            break;
        default:
            sceGuBlendFunc(0, 2, 3, 0, 0);
            break;
        }
    }
}
#ifdef __cplusplus
}
#endif
