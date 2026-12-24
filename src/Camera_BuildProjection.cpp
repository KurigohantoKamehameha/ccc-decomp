#include "game/vec.h"
#include "game/camera.h"
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void sceVfpuPerspectiveMatrix(float *, float, float, float, float);
extern "C" void Camera_BuildProjection(Camera *);

extern "C" void Camera_BuildProjection(Camera *c)
{
    float m[16];
    sceVfpuPerspectiveMatrix(m, c->fov, (float)c->width / (float)c->height, c->zNear, c->zFar);
    memcpy(c->projection, m, 0x40);
}
