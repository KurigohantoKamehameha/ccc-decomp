#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetUp(Camera *c, const Vec3W *v)
{
    c->up = *v;
    c->dirty |= 2;
}
