#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/screen_fx_funcs.h"

extern "C" {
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
