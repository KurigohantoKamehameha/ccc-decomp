#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"

void Camera_SetEye(Camera *c, const Vec3W *v)
{
    c->eye = *v;
    c->dirty |= 2;
}
