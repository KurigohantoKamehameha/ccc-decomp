#include "game/field_scene.h"

extern "C" int FieldScene_GetAreaId(FieldScene *fieldScene)
{
    return fieldScene->areaId;
}
