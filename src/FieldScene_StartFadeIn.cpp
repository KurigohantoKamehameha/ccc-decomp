#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/screen_fx_funcs.h"

extern "C" {
void FieldScene_StartFadeIn(FieldScene *fieldScene)
{
    int t = fieldScene->fadeInFrames;
    if (t > 0) {
        if (!fieldScene->whiteFade) {
            ScreenFx_StartFieldFade(0xFF000000, 0, t);
            return;
            return;
        }
        ScreenFx_StartFieldFade(0xFFFFFFFF, 0xFFFFFF, t);
    }
}
}
