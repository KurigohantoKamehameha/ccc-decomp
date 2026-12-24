#include "game/emitter.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int D_08AEFE70;
extern unsigned int D_08AEFE74;
void EffectRender_ResetColor(void);
int ColorKeys_GetBlend(int);
void sceGuBlendFunc(int, int, int, int, int);
void EffectRender_ResetDepth(void);
void EffectRender_ResetTexCount(void);
void sceGuDepthMask(int);

void Emitter_SetBlend(struct Emitter *a)
{
    int one = 1;
    int c;
    if (D_08AEFE70 != a->kind) {
        if (!a->kind) {
            EffectRender_ResetColor();
        }
        D_08AEFE70 = a->kind;
    }
    c = ColorKeys_GetBlend((int)a->colorKeys);
    if (c != D_08AEFE74) {
        if (c == 0) {
            sceGuBlendFunc(0, 2, 3, 0, 0);
        } else if (c == one) {
            sceGuBlendFunc(0, 2, 10, 0, -1);
        } else if (c == 2) {
            sceGuBlendFunc(2, 2, 10, 0, -1);
        } else if (c == 3) {
            sceGuBlendFunc(1, 2, 0, 0, 0);
        }
        D_08AEFE74 = c;
    }
    EffectRender_ResetDepth();
    EffectRender_ResetTexCount();
    sceGuDepthMask(1);
}
#ifdef __cplusplus
}
#endif
