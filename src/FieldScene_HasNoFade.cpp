#include "game/field_scene.h"
#include "game/field_scene_funcs.h"

int FieldScene_HasNoFade(FieldScene *fieldScene)
{
    return (fieldScene->fadeOutFrames < 1);
}
