#include "game/vec.h"
#include "game/camera.h"
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void Vfpu_Mat4LookAt(float *, const Vec4 *, const Vec4 *, const Vec4 *);
extern "C" void sceVfpuMatrix4RotZ(float *, const float *, float);
extern "C" void Camera_BuildView(Camera *);

extern "C" void Camera_BuildView(Camera *c)
{
    Vec4 eye, at, up;
    float m[16];
    eye.x = c->eye.x;
    eye.y = c->eye.y;
    eye.z = c->eye.z;
    eye.w = 1.0f;
    at.x = c->target.x;
    at.y = c->target.y;
    at.z = c->target.z;
    at.w = 1.0f;
    up.x = c->up.x;
    up.y = c->up.y;
    up.z = c->up.z;
    up.w = 1.0f;
    Vfpu_Mat4LookAt(m, &eye, &at, &up);
    sceVfpuMatrix4RotZ(m, m, c->roll * 0.017453292f);
    memcpy(c->view, m, 0x40);
}
