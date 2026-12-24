#include "game/vec.h"
#include "game/camera.h"

extern "C" void Camera_SetEye(Camera *c, const Vec3W *v)
{
    c->eye = *v;
    c->dirty |= 2;
}
