#include "game/field_scene.h"

extern "C" void FieldScene_ClearFade(FieldScene *fieldScene)
{
    fieldScene->fadeInFrames = 0;
    fieldScene->fadeOutFrames = 0;
    fieldScene->whiteFade = 0;
}
