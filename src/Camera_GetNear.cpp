#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

float Camera_GetNear(Camera *c)
{
    return c->zNear;
}
