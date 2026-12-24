#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

float Camera_GetFar(Camera *c)
{
    return c->zFar;
}
