#include "game/field_scene.h"

extern "C" int FieldScene_HasNoFade(FieldScene *fieldScene)
{
    return (fieldScene->fadeOutFrames < 1);
}
