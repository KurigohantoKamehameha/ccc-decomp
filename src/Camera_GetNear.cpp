#include "game/vec.h"
#include "game/camera.h"

extern "C" float Camera_GetNear(Camera *c)
{
    return c->zNear;
}
