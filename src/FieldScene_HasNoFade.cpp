#include "game/field_scene.h"

extern "C" int FieldScene_HasNoFade(FieldScene *p0)
{
    return (p0->fadeOutFrames < 1);
}
