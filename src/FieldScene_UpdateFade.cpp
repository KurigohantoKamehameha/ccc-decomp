#include "game/field_scene.h"

extern "C" {
int ScreenFx_IsFieldFadeDone(void);

int FieldScene_UpdateFade(struct FieldScene *o)
{
    if (o->fadeInFrames <= 0)
        return 1;
    if (ScreenFx_IsFieldFadeDone()) {
        o->fadeInFrames = 0;
        o->fadeOutFrames = 0;
        o->whiteFade = 0;
        return 1;
    }
    return 0;
}
}
