#include "game/field_scene.h"

extern "C" {
extern void ScreenFx_StartFieldFade(unsigned int, unsigned int, int);

void FieldScene_StartFadeIn(FieldScene *o)
{
    int t = o->fadeInFrames;
    if (t > 0) {
        if (!o->whiteFade) {
            ScreenFx_StartFieldFade(0xFF000000, 0, t);
            return;
            return;
        }
        ScreenFx_StartFieldFade(0xFFFFFFFF, 0xFFFFFF, t);
    }
}
}
