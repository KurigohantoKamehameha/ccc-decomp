#include "game/vec.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"

void Camera_BuildProjection(Camera *c)
{
    float m[16];
    sceVfpuPerspectiveMatrix(m, c->fov, (float)c->width / (float)c->height, c->zNear, c->zFar);
    memcpy(c->projection, m, 0x40);
}
