#include "game/field_scene.h"

extern "C" void FieldScene_ClearFade(FieldScene *p0)
{
    p0->fadeInFrames = 0;
    p0->fadeOutFrames = 0;
    p0->whiteFade = 0;
}
