#include "game/field_scene.h"

extern "C" {
int ScreenFx_IsFieldFadeDone(void);

int FieldScene_UpdateFade(FieldScene *fieldScene)
{
    if (fieldScene->fadeInFrames <= 0)
        return 1;
    if (ScreenFx_IsFieldFadeDone()) {
        fieldScene->fadeInFrames = 0;
        fieldScene->fadeOutFrames = 0;
        fieldScene->whiteFade = 0;
        return 1;
    }
    return 0;
}
}
