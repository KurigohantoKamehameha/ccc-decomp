#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetTarget(Camera *c, const Vec3W *v)
{
    c->target = *v;
    c->dirty |= 2;
}
