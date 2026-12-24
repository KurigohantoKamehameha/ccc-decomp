#include "game/vec.h"
#include "game/camera.h"

extern "C" float Camera_GetFar(Camera *c)
{
    return c->zFar;
}
